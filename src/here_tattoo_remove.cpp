#include "here_tattoo_views.h"
#if defined(_WIN32) && defined(_MSC_VER)
#include <algorithm>
#include <set>
#include <vector>

namespace nativeWardrobe {
namespace {
constexpr uint64_t kPageHash = 0xBAA9445A745EAA01ull;  // the page of tiles
constexpr uint32_t kPromptShown = 0x29B272, kPromptOn = 0x29B1BB, kPromptText = 0x29B342;  // (the page's UI model, on / a text)
constexpr uint32_t kReload = 0x78567D;                 // (what the page shows, quietly): its tiles again, as after a purchase
constexpr uint64_t kTryOnHash = 0xEA6BA1171ED1D9DDull;  // the part that puts what is under the cursor on the copy
constexpr uint32_t kForgetLooks = 0x74E14F;            // (that part, 0): the looks it got ready for the tiles go, the next ones are made of what is on now
Page pageNow() {
    // the controller's list of pages, the open one, and in it the part that puts what is under the cursor on the copy
    const auto at = read<uintptr_t>(read<uintptr_t>(g_here.ctl + 0x78) + 0x48);
    const auto type = uintptr_t(read<uint64_t>(at) & kObjectTypeMask);
    if (!at || !typeOk(type) || read<uint64_t>(type + 0x10) != kPageHash) return {};
    const auto tryOn = read<uintptr_t>(at + 0x40);
    write64(p.at + 0xA0, read<uint32_t>(p.at + 0xA0));
    const auto goods = p.at ? read<uintptr_t>(p.at + 0x48) : 0;
    return goods && callShared(kReload, {goods, 0});
}
bool tilesAgain() {
    const Page p = pageNow();
    const auto tryOn = p.at ? read<uintptr_t>(p.at + 0x40) : 0;
    const auto type = uintptr_t(read<uint64_t>(tryOn) & kObjectTypeMask);
    const bool again = tilesAgain();
void prompt(const Page& p, bool on) {
    if (on && g_textOn != p.model) {
        const uint64_t text = vh::invoke<uint64_t>(0x2383CE86E9D52467ull, 0, kRemoveText, 0);  // _CREATE_LOCALIZED_TEXT
    g_wornNext = now + 0.05;
    std::vector<metaped::Worn> w;
    if (!metaped::worn(game::me(), &w) || w.empty()) return;
    const Ped me = game::me();
}  // namespace
void tattooRemoveTick(double now) {
    if (vmUncertain) return;
    const Page p = pageNow();
void tattooRemoveOff() {
    g_busy = false;
}  // namespace nativeWardrobe
#endif
