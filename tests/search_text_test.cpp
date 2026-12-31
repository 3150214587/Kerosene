#include "../src/search_text.h"
int main() {
    using namespace searchtext;
    CHECK(fold("").empty(), "nothing stays nothing");
    CHECK(fold("Search ALL") == "search all", "A to Z");
    CHECK(fold(u8"IıİiI\u0307") == "iiiii", "every I is an i, a pasted combining dot too");
    CHECK(finds(u8"Korumaları İyileştir", u8"iyileştir"), "a word inside a name");
    CHECK(finds(u8"İç Mekânda Depar", u8"iç") && finds(u8"İsyan Modu", "isyan") && finds(u8"İkincil Mavi", "ikincil"), "a name that starts with a dotted capital I");
    CHECK(fold(u8"露西娅（Lucia）") == u8"露西娅（lucia）", "Chinese stays, the letters in it don't matter");
    CHECK(terms("").empty() && terms("  \t ").empty(), "no words");
    const auto words = terms(fold(u8" \tİkincil   MAVİ\t"));
    CHECK(words.size() == 2 && words[0] == "ikincil" && words[1] == "mavi", "words between spaces and tabs");
    return g_fail ? 1 : 0;
}
