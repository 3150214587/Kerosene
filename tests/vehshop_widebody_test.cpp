// #675. Run from the repository root with MinGW-w64. LTO drops the rest of the shop.
// g++ -std=c++17 -O1 -flto=2 -fwhole-program -DVICEHOOK_BUILDING -Isrc -Isdk/vicehook/inc tests/vehshop_widebody_test.cpp src/vehmods.cpp src/util.cpp src/utf8.cpp -o build/vehshop_widebody_test.exe
#include "../src/vehshop.cpp"
#include <cstdio>

static int passed, failed;
static void check(bool ok, const char* what) {
    if (ok) ++passed;
    else ++failed, std::printf("FAIL: %s\n", what);
}

// Fictional slots. Only the model keys and part ids come from the data.
constexpr uint32_t slot = 0xA001, old = 0xB001, paint = 0xB002, kit = 0xDD804EE6;
static Vehicle car{1, 1};
static uint64_t model;
static int fits = 1, writes, readsLeft = -1;
static bool blocked, listFailed, hideBody;
static uint32_t itemSlot = slot, body = old;
static std::vector<uint32_t> fitted(uint64_t) {
    if (!body || hideBody) return {paint};
    return {body, paint};
}
static void add(uint64_t, uint32_t item) { ++writes; body = item; }
static int fitCheck(Vehicle, uint32_t item) { return item == kit ? fits : 0; }

HMODULE g_module;
void logLine(const char*) {}
namespace wine { void noteToast() {} }
namespace ui {
Settings settings;
void notice(const std::string&, bool) {}
bool isOpen() { return false; }
int currentMenu() { return -1; }
void refresh() {}
Menu& Menu::action(std::string label, std::string, std::function<void()> fn) {
    items.emplace_back();
    items.back().label = label;
    items.back().fn = fn;
    return *this;
}
Menu& Menu::val(std::function<std::string()> f) { items.back().value = f; return *this; }
Menu& Menu::exp() { items.back().badge = Badge::Exp; return *this; }
}
namespace i18n { std::string tr(std::string_view s) { return std::string(s); } }
namespace models { std::string vehicleName(uint64_t) { return "test"; } }
namespace vpresets { bool unmoddable(const Vehicle&) { return blocked; } }
namespace game {
Vehicle vehicle() { return car; }
bool exists(const Entity& v) { return v.valid(); }
uint64_t modelOf(const Entity&) { return model; }
bool nativeOk(uint64_t id) {
    return id == vshop::kGetSlot || id == vshop::kFit || id == vshop::kRemove || id == vshop::kItemSlot;
}
}
static uint64_t call, args[8], result;
static int count;
void nativeInit(uint64_t id) { call = id; count = 0; }
void nativePush64(uint64_t cell) { args[count++] = cell; }
uint64_t* nativeCall() {
    if (call == vshop::kItemSlot) result = args[0] == kit ? itemSlot : args[0] == old ? slot : slot + 1;
    else if (call == vshop::kGetSlot) {
        result = readsLeft == 0 ? args[2] : args[2] == slot ? body : paint;
        if (readsLeft > 0) --readsLeft;
    } else check(false, "unexpected native write");
    return &result;
}

int main() {
    // Match each candidate against the actual presets shipped with the shop.
    int matches = 0;
    for (const auto& line : util::readLines(L"data\\vehicle_model_parts.txt")) {
        if (line.empty() || line.front() == '#') continue;
        auto fields = util::split(line, '|');
        const uint32_t item = vshop::widebodyPart(util::modelKey(fields[0]));
        if (!item) continue;
        ++matches;
        const auto ids = util::split(fields.at(1), ',');
        check(std::find(ids.begin(), ids.end(), util::fmt("%X", item)) != ids.end(), fields[0].c_str());
    }
    check(matches == 4, "four model-specific preset matches");
    for (const char* name : {"tempesta", "dubsta", "unknown"})
        check(!vshop::widebodyPart(util::modelKey(name)), name);

    model = util::modelKey("elegy");
    vshop::g_loaded = true;
    auto catalog = [](bool setup) {
        vshop::forgetCatalog();
        vmods::simReset(true, 1);
        vmods::simSlot(slot, {old});  // kit isn't for sale by itself
        vmods::simCatalogItem(old, slot);
        vmods::simCatalogItem(kit, slot);
        vmods::simCatalogItem(paint, slot + 1);
        if (setup) vmods::simItemData(kit, true, {paint}, {});
        vmods::simHooks(add, fitted);
    };
    auto& api = vshop::api();
    api.get = [](Vehicle v, uint32_t* out, int) {
        if (listFailed) return -1;
        const auto ids = fitted(v.a);
        std::copy(ids.begin(), ids.end(), out);
        return int(ids.size());
    };
    api.add = [](Vehicle v, uint32_t h) { add(v.a, h); return TRUE; };
    auto menu = [] { ui::Menu page; vshop::widebodyRow(page, vshop::car(true)); return page; };
    api.fits = fitCheck;
    vmods::simReset(false, 0);
    check(menu().items.empty(), "unreadable vehicle list");
    vshop::forgetCar();
    catalog(false);
    check(menu().items.empty(), "incomplete part API");
    api.remove = [](Vehicle, uint32_t item) {
        check(item == kit && body == kit, "only remove the fitted kit");
        ++writes;
        body = 0;
        return TRUE;
    };
    api.fits = nullptr;
    check(menu().items.empty(), "no vehicleModFits export");
    api.fits = fitCheck;
    fits = 0;
    check(menu().items.empty(), "the part is for a different model");
    fits = -1;
    auto page = menu();
    check(page.items.size() == 1 && page.items[0].label == "Widebody Kit" && page.items[0].badge == ui::Badge::Exp,
          "one experimental action");
    if (page.items.empty()) return 1;
    auto& row = page.items[0];
    row.fn();
    check(!writes, "ViceHook can't verify fit yet");
    fits = 0; row.fn();
    check(!writes, "fit rejected after opening the page");
    fits = 1;
    row.fn();
    check(!writes && vshop::g_catalogState == 1, "wait for the game catalog");
    vshop::tick(util::now());  // fewer than eight samples: slots are classified on the next tick
    check(vshop::g_catalogState == 2, "catalog ready");
    car = {}; row.fn(); car = {1, 1};
    check(!writes, "on foot");
    ++car.a; row.fn(); --car.a;
    check(!writes, "old row after switching cars");
    model = util::modelKey("tempesta"); row.fn();
    check(!writes && menu().items.empty(), "changed model");
    model = util::modelKey("elegy");
    blocked = true; row.fn(); blocked = false;
    check(!writes, "unmoddable vehicle");
    readsLeft = 0; body = 0; row.fn(); body = old; readsLeft = -1;
    check(!writes, "can't read the original part");
    itemSlot = 0; row.fn();
    itemSlot = slot + 1; row.fn(); itemSlot = slot;
    check(!writes, "unknown slot or disagreement with the catalog");
    catalog(true); row.fn(); vshop::tick(util::now()); row.fn();
    check(!writes && !vshop::changing(car) && !vshop::stockOf(car, false), "never apply an entire setup");

    catalog(false); row.fn(); vshop::tick(util::now()); row.fn();
    check(writes == 1 && body == kit && row.value() == "Fitted", "kit fitted alone");
    check(vshop::stockParts(car, false) == setups::Slots{{slot, old}}, "only the original body part saved");
    model = util::modelKey("allander");
    check(row.value().empty(), "old fitted mark after a model change on the same handle");
    model = util::modelKey("elegy");
    row.fn();
    check(writes == 1, "repeat press while fitting");
    const double t = util::now();
    vshop::tick(t + 1);
    row.fn();
    check(writes == 1 && !vshop::changing(car), "already fitted");
    vshop::backToStock();
    vshop::tick(t + 2);
    row.fn();
    check(writes == 2 && body == old && vshop::changing(car), "wait for the stock check");
    vshop::tick(t + 3);
    check(writes == 2 && body == old && row.value().empty() && !vshop::changing(car), "Back to Stock");

    // Each failed selection must leave even a previously untouched car alone.
    auto refuse = [&](const char* reason, bool failAfterDisplay = false) {
        ++car.a;
        body = old;
        auto page = menu();
        const int before = writes;
        if (page.items.empty()) return check(false, "expected a widebody action");
        if (failAfterDisplay) {
            check(page.items[0].value().empty(), "prime the display cache");
            listFailed = true;
        }
        page.items[0].fn();
        listFailed = false;
        check(writes == before && body == old && !vshop::changing(car) && !vshop::stockOf(car, false), reason);
    };
    listFailed = true;
    refuse("getVehicleParts failed despite a readable slot");
    refuse("cached display can't authorize a fit", true);
    hideBody = true;
    refuse("slot and parts list disagree about the original");
    hideBody = false;
    vmods::simHooks(add, nullptr);
    refuse("can't read fitting queues");
    vmods::simHooks(add, fitted);
    vmods::simQueues(nullptr, [](uint64_t, auto* adding, auto*) { adding->push_back(kit); });
    refuse("game is still adding a part");
    vmods::simQueues(nullptr, [](uint64_t, auto*, auto* leaving) { leaving->push_back(old); });
    refuse("game is still removing a part");
    vmods::simQueues(nullptr, nullptr);

    ++car.a;
    body = 0;
    auto empty = menu();
    if (empty.items.empty()) return 1;
    auto& action = empty.items[0];
    const int before = writes;
    readsLeft = 1;  // the verified empty slot is the only successful read
    action.fn();
    readsLeft = -1;
    vshop::tick(t + 4);
    check(writes == before + 1 && body == kit && vshop::stockParts(car, false) == setups::Slots{{slot, 0}},
          "remember the verified empty slot even if a second read would fail");
    vshop::backToStock();
    vshop::tick(t + 5);
    vshop::tick(t + 6);
    check(writes == before + 2 && !body && action.value().empty() && !vshop::changing(car), "restore an empty slot");

    // A regular slot pick still reads its own original. Don't let a widebody press interrupt it.
    ++car.a;
    body = kit;
    auto regular = menu();
    if (regular.items.empty()) return 1;
    vshop::fit(car, slot, old, false);
    regular.items[0].fn();
    check(body == old && vshop::stockParts(car, false) == setups::Slots{{slot, kit}}, "wait for a regular slot pick");
    vshop::tick(t + 7);
    vshop::backToStock();
    vshop::tick(t + 8);
    vshop::tick(t + 9);
    check(body == kit && !vshop::changing(car), "restore a kit that was on the car to begin with");
    std::printf("%d passed, %d failed\n", passed, failed);
    return failed ? 1 : 0;
}
