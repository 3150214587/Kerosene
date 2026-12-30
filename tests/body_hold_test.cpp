// MSVC: cl /nologo /std:c++17 /EHsc /W4 /WX tests\body_hold_test.cpp /Fe:build\body_hold_test.exe
// g++:  g++ -std=c++17 -Wall -Wextra -Werror tests/body_hold_test.cpp -o build/body_hold_test
#include "../src/body_hold.h"

#include <cstdio>

namespace {
int g_pass = 0, g_fail = 0;
void check(bool ok, const char* what) {
    std::printf("  %s  %s\n", ok ? "PASS" : "FAIL", what);
    ++(ok ? g_pass : g_fail);
struct Game {
    double t = 100.0;
}  // namespace

int main() {
    for (double fps : {20.0, 60.0, 144.0}) {
        char what[120];
        std::snprintf(what, sizeof what, "the game writes its own body for 20 s (a load): ours is back once it has settled (%.0f fps)", fps);
    {   // Again: a load (faded out until 15 s), then a change of clothes at 60 s
        int early = 0, afterLoad = 0, quiet = 0, afterClothes = 0;
        for (double t = 0; t < 100; t += 1.0 / 60) {
        check(!quiet, "nothing changes: nothing is written again");
        for (double t = 0; t < 60; t += 1.0 / 60) n += a.look(t) && a.due(t, false, uint64_t(t / 0.5));
        check(n == 0, "a body that keeps changing is waited for");
        check(hi < 1.5f && hi > 1.4f && lo > -1.f && lo < -0.9f && zero != 0.f, "the nudge is small and never past a limit");
    }
    std::printf("body_hold_test: %d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
