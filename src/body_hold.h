// No game, no Windows: tests/body_hold_test.cpp.
#pragma once
#include <cstdint>
#include <map>
namespace bodyhold {

constexpr double kWindow = 3.0;  // s the corrections are counted over
constexpr int kFights = 45;      // corrections in it before a control is left to the game
// Toward zero, so a value at its limit stays inside it.
inline float nudged(float v) { return v > 0.f ? v - kNudge : v + kNudge; }
            if (now - c.since > kWindow) {
                c.since = now;
                c.left = true;
    struct Control {
    std::map<uint32_t, Control> m_controls;
constexpr double kLookEvery = 0.5;                  // s between two looks at the game
constexpr double kAgainAfter[] = {1.0, 4.0, 10.0};  // s after the last change
constexpr int kAgains = int(sizeof kAgainAfter / sizeof *kAgainAfter);

class Again {
public:
    // Time to look at the game (due() next)?
    bool look(double now) const { return now >= m_next; }
    // unsettled: a fade or a character switch; body: what the ped is made of (its store, skeleton and pieces), as one
    bool due(double now, bool unsettled, uint64_t body) {
        m_next = now + kLookEvery;
        if (unsettled || !m_seen || body != m_body) {
            m_seen = true;
            m_body = body;
            m_since = now;
            m_done = 0;
            return false;
        }
        if (m_done >= kAgains || now - m_since < kAgainAfter[m_done]) return false;
        ++m_done;
        return true;
    double m_next = 0, m_since = 0;
    uint64_t m_body = 0;
    int m_done = 0;
}  // namespace bodyhold
