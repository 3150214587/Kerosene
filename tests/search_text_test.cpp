// From an x64 Native Tools prompt:
// cl /std:c++17 /EHsc /utf-8 /Isrc tests\search_text_test.cpp src\utf8.cpp && search_text_test.exe
#include "search_text.h"
#include <cassert>
#include <iostream>

int main() {
    using namespace searchtext;
    assert(fold("").empty());
    assert(fold("Search ALL") == "search all");
    assert(fold(u8"IıİiI\u0307") == "iiiii");
    assert(fold(u8"Korumaları İyileştir").find(fold(u8"iyileştir")) != std::string::npos);
    assert(fold(u8"İç Mekânda Depar").find(u8"iç") == 0);
    assert(fold(u8"İsyan Modu").find("isyan") == 0);
    assert(fold(u8"İkincil Mavi").find("ikincil") == 0);
#ifdef _WIN32
    assert(fold(u8"ışık") == fold(u8"IŞIK"));
    assert(fold(u8"ÉCOLE БРИАН ŞÜKRÜ") == u8"école бриан şükrü");
#endif
    assert(fold(u8"露西娅（Lucia）") == u8"露西娅（lucia）");
    assert(terms("  \t ").empty());
    const auto words = terms(fold(u8" \tİkincil   MAVİ\t"));
    assert(words.size() == 2 && words[0] == "ikincil" && words[1] == "mavi");
    std::cout << "Search normalization and tokenization passed\n";
}
