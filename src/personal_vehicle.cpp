// Kerosene - Make It My Personal Vehicle (EXP; fraustiz's #419). Vehicle > Make It My Personal Vehicle hands the vehicle you're driving to the
// The functions and layouts were found by the scripthook-vi project; this code is Kerosene's own.
#if defined(_WIN32) && defined(_MSC_VER)
namespace personalVehicle {
constexpr uint32_t kVehicles = 0x0E8E47D1;  // the story's vehicle program
constexpr int kSerialDecor = 0x45EEBD7D;
constexpr uint32_t kReason = 0x8DDD3E99;
constexpr DWORD kPollMs = 500, kTimeoutMs = 10000;
bool g_running = false;
    if (!game::exists(game::me()) || ENTITY::IS_ENTITY_DEAD(game::me())) return "the story character is not ready";
    if (STREAMING::IS_PLAYER_SWITCH_IN_PROGRESS()) return "Wait for the character switch to finish";
    if (CAM::IS_SCREEN_FADED_OUT()) return "Wait for the loading screen to finish";
    return nullptr;
    const int serial = DECORATOR::DECOR_GET_INT(v, kSerialDecor);
    return serial == -1 ? 0 : uint32_t(serial);
struct ItemId {
    uint64_t a = 0, b = 0;
    bool valid() const { return a || b; }
struct Session {
    uintptr_t image = 0;
    uint32_t key = 0;
        const auto owner = importProgram(script.root, program);
    // This lead's vehicle manager; 0 when it isn't there or more than one could be it.
    uintptr_t manager() const {
        uintptr_t found = 0;
        bool several = false;
            auto candidate = read<uintptr_t>(services + 0x58);
            for (uintptr_t at = 8; !serves(candidate) && at < 0x200; at += 8) candidate = read<uintptr_t>(services + at);
            if (!serves(candidate)) continue;
            several |= found && found != candidate;
            found = candidate;
    // Every item of the garage. False when the game doesn't give the list.
    bool items(uint64_t garage, std::vector<ItemId>& out) const {
        uint64_t listed = 0, all = 0, size = 0;
        if (!call(kSharedProgram, 0x612CD5, {garage, reinterpret_cast<uint64_t>(&all)}, &listed, 1) || !all) return false;
        for (uint32_t n = 0; n < uint32_t(size); ++n) {
            uint64_t cells[8]{};  // a list element is eight cells, the item's id first
            out.push_back({cells[0], cells[1]});
        }
        return true;
        if (uint32_t(tracked) != UINT32_MAX) g.tracked = uint32_t(tracked);
    const DWORD start = GetTickCount();
        const bool here = !blocked() && playing() == s.key && game::exists(v);
        const auto now = s.manager();
        if (!now) continue;
}  // namespace

void replace() {
    if (g_running) return;
    if (vmUncertain) return util::notify("Personal Vehicle: restart the game before retrying");
    if (const char* why = blocked()) return util::notify("Personal Vehicle: %s", i18n::tr(why).c_str());
    Session s;
    s.image = reinterpret_cast<uintptr_t>(getGameBase());
    s.key = playing();
    const auto me = game::me();
        return util::notify("Personal Vehicle: drive the vehicle as Jason or Lucia in free roam");
    if (PERSCHAR::_GET_PERSCHAR_PED_INDEX(PERSCHAR::VI_GET_PERSISTENT_CHARACTER(s.key)) != me)
        return util::notify("Personal Vehicle: the story character is not ready");
    const Vehicle v = game::vehicle();
    g_running = jobs::post("Make It My Personal Vehicle", [s, v, confirmed] {
        g_running = false;
}  // namespace personalVehicle
#else
namespace personalVehicle {
void replace() { util::notify("Personal Vehicle: unsupported game build"); }  // the simulator
}  // namespace personalVehicle
#endif
