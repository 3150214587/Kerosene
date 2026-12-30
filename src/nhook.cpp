// Kerosene - hooks on single natives of the game's scripts (the Here menus): a jump at the start of a native's handler, checked first, to
// a stub of ours, and a way on to the game's own. Taken out again on unload. Game build 1.0.2.1 only.
#include "kerosene.h"

#ifdef _MSC_VER
namespace nhook {
namespace {
bool readable(uint64_t p, size_t n) {
    if (p < 0x10000 || p > 0x00007FFFFFFFFFFFull || p + n < p) return false;
    MEMORY_BASIC_INFORMATION mi;
    for (uint64_t q = p & ~0xFFFull; q < p + n; q += 0x1000)
        if (!VirtualQuery(reinterpret_cast<void*>(q), &mi, sizeof(mi)) || mi.State != MEM_COMMIT || (mi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) ||
            !(mi.Protect & 0xEE))
            return false;
    return true;
}
// The two shapes these handlers start with; every byte up to the first jump is position independent.
//   push rsi; sub rsp, NN; cmp dword [rcx+10h], 0; mov rsi, rcx                      (12 bytes, then js rel32)
//   push rsi; push rdi; sub rsp, NN; cmp dword [rcx+10h], 0; mov rsi, rcx            (13 bytes, then js rel8)
//   push rsi; push rdi; push rbx; sub rsp, NN; cmp ...; mov rsi, rcx                 (14 bytes, 5A40EA054C33F259)
// In general: one to four one-byte pushes (rsi, rdi, rbx, rbp), then exactly those three instructions, then the js.
int prologue(const uint8_t* p) {
    int i = 0;
    while (i < 4 && (p[i] == 0x56 || p[i] == 0x57 || p[i] == 0x53 || p[i] == 0x55)) ++i;
    if (!i) return 0;
    if (!(p[i] == 0x48 && p[i + 1] == 0x83 && p[i + 2] == 0xEC)) return 0;  // sub rsp, imm8
    i += 4;
    if (!(p[i] == 0x83 && p[i + 1] == 0x79 && p[i + 2] == 0x10 && p[i + 3] == 0x00)) return 0;  // cmp dword [rcx+10h], 0
    i += 4;
    if (!(p[i] == 0x48 && p[i + 1] == 0x89 && p[i + 2] == 0xCE)) return 0;  // mov rsi, rcx
    i += 3;
    if (!(p[i] == 0x78 || (p[i] == 0x0F && p[i + 1] == 0x88))) return 0;  // js
    return i >= 12 && i <= 15 ? i : 0;
    DWORD old = 0;
    if (!VirtualProtect(at, 16, PAGE_EXECUTE_READWRITE, &old)) return false;
    FlushInstructionCache(GetCurrentProcess(), at, 16);
Extra g_extra[24];
}  // namespace
bool attach(uint32_t rva, void (*stub)(void*), void (**original)(void*)) {
    const uint8_t* base = static_cast<const uint8_t*>(getGameBase());
    if (!base || getGameVersion() != KEROSENE_GAME_BUILD || !stub || !original) return false;
    int slot = -1;
    for (int i = 0; i < 24; ++i) {
    if (slot < 0) return false;
    Extra& h = g_extra[slot];
    h.rva = rva;
    h.at = const_cast<uint8_t*>(base) + rva;
    if (!readable(reinterpret_cast<uint64_t>(h.at), 16)) return false;
    h.stolen = prologue(h.was);
    if (!h.stolen) {
        util::log("nhook: game+0x%X doesn't start as a native handler does: left alone", rva);
        return false;
    const uint8_t back[6] = {0xFF, 0x25, 0, 0, 0, 0};
    const uint64_t rest = reinterpret_cast<uint64_t>(h.at) + uint64_t(h.stolen);
    *original = reinterpret_cast<void (*)(void*)>(&c.own[0]);
    const uint64_t to = reinterpret_cast<uint64_t>(&c);
    h.on = true;
    util::log("nhook: game+0x%X goes through Kerosene now (%d bytes moved)", rva, h.stolen);
    return true;
void detach(uint32_t rva) {
    for (Extra& h : g_extra)
// Unloading: the game's bytes back, whatever else happens (no natives).
void shutdown() {
    for (Extra& h : g_extra)
}  // namespace nhook
#else
namespace nhook {
bool attach(uint32_t, void (*)(void*), void (**)(void*)) { return false; }
void detach(uint32_t) {}
void shutdown() {}
}  // namespace nhook
#endif
