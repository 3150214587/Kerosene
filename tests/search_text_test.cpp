// Compile with src/utf8.cpp. No game process is needed.
#include "search_text.h"
#include <cassert>
#include <iostream>

int main() {
    using namespace searchtext;
    assert(fold("") == "");
    assert(fold("CS_Brian_HEDER") == "cs_brian_heder");
    assert(fold(u8"IıİiI\u0307") == "iiiii");
    assert(fold(u8"Korumaları İyileştir").find(u8"iyileştir") != std::string::npos);
    assert(fold(u8"İç Mekânda Depar").find(u8"iç") == 0);
#ifdef _WIN32
    assert(fold(u8"ÉCOLE БРИАН ŞÜKRÜ") == u8"école бриан şükrü");
#endif
    assert(fold(u8"露西娅（Lucia）") == u8"露西娅（lucia）");
    const auto index = fold(u8"cs_brian_heder\nCs Brian Heder\n布莱恩·赫德 (Brian Heder)");
    for (const auto& q : {"CS_BRIAN_HEDER", "brian heder", " Heder\tBRIAN ", u8"赫德 Brian", u8"布莱恩", "cs_ heder"})
        assert(matches(index, terms(fold(q))));
    assert(!matches(index, terms(fold(u8"布莱恩 Mandy"))));
    assert(terms("  \t ").empty());
    assert(matches(index, {}));
    std::cout << "Search normalization and multilingual matching passed\n";
}
