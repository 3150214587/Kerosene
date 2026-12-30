// Kerosene - the real locale loader with two in-memory files. A translation that loses
// every placeholder must fall back to English just like one with the wrong placeholder.
//
//   cl /std:c++17 /EHsc /MT /utf-8 /W4 /WX /wd4324 /D_CRT_SECURE_NO_WARNINGS /Isrc /Isdk\vicehook\inc tests\i18n_format_test.cpp
#define NOMINMAX
#define VICEHOOK_BUILDING
#include "../src/i18n.cpp"

#include <cstdio>

namespace util {
void log(const char*, ...) {}
std::wstring dataDir() { return L""; }
std::wstring toWide(const std::string& s) { return {s.begin(), s.end()}; }
std::string toUtf8(const std::wstring&) { return {}; }
std::string upper(std::string s) { return s; }
std::string trim(const std::string& s) { return s; }
bool Ini::load(const std::wstring&) { return false; }
std::string Ini::get(const std::string&, const std::string& def) const { return def; }
std::vector<std::string> readLines(const std::wstring& path) {
    if (path == L"locales\\en-US.ini") return {
        "text.1F78D90E823ED056=%d outfit slots",
        "text.0A9CDF61BDB4A892=Body Shape: %s",
        "text.8FA7D64D12447AAA=%d%%",
        "text.996AFF766FB581E7=Label: %s",
        "name.test.partial=%d of %d",
        "name.test.percent=Save 20% off",
        "text.1FAD3114411DFA62=Save 20%off",
        "text.AF453B1F19511940=Save 20%off on %d items",
        "text.E010457208116C1B=%sfoo",
        "text.B4815D7E1A0EFC45=Room 2%d",
        "text.E0A43C8BBACCD06D=Level 3%lld",
        "text.DB8BBC069EA0F067=Save 20%off today",
        "text.7AE12002B3107990=Charge 10%%",
        "name.test.literal=100% is enough",
        "name.test.wrong=Count: %d",
    };
    if (path == L"locales\\zh-CN.ini") return {
        "text.1F78D90E823ED056=服装栏位",
        "text.0A9CDF61BDB4A892=体型：%s",
        "text.8FA7D64D12447AAA=",
        "text.996AFF766FB581E7=标签",
        "name.test.partial=共 %d 个",
        "name.test.percent=省两成",
        "text.1FAD3114411DFA62=省两成",
        "text.AF453B1F19511940=省两成",
        "text.E010457208116C1B=测试",
        "text.B4815D7E1A0EFC45=房间",
        "text.E0A43C8BBACCD06D=等级",
        "text.DB8BBC069EA0F067=省两成 %s",
        "text.7AE12002B3107990=收费",
        "name.test.literal=足够了",
        "name.test.wrong=数量：%s",
        "name.test.extra=额外",
        "name.test.unknown=%d",
    };
    return {};
}
}  // namespace util

int main() {
    int failed = 0;
    auto check = [&](bool ok, const char* what) {
        if (!ok) { std::printf("FAIL  %s\n", what); ++failed; }
    };
    i18n::setLanguage("zh-CN");
    check(i18n::tr("%d outfit slots") == "%d outfit slots", "missing count");
    check(i18n::tr("%d%%") == "%d%%", "empty translation of a percentage");
    check(i18n::tr("Label: %s") == "Label: %s", "missing string argument");
    check(i18n::name("test", "partial", "%d of %d") == "%d of %d", "one of two counts missing");
    check(i18n::name("test", "percent", "Save 20% off") == "省两成", "percent followed by a space");
    check(i18n::tr("Save 20%off") == "省两成", "compact percentage");
    check(i18n::tr("Save 20%off on %d items") == "Save 20%off on %d items", "real count after compact percentage");
    check(i18n::tr("%sfoo") == "%sfoo", "conversion next to a word");
    check(i18n::tr("Room 2%d") == "Room 2%d", "conversion after a digit");
    check(i18n::tr("Level 3%lld") == "Level 3%lld", "length modifier after a digit");
    check(i18n::tr("Save 20%off today") == "Save 20%off today", "extra translated conversion");
    check(i18n::tr("Charge 10%%") == "Charge 10%%", "escaped percent");
    check(i18n::tr("Body Shape: %s") == "体型：%s", "matching format");
    check(i18n::name("test", "literal", "100% is enough") == "足够了", "percent in prose");
    check(i18n::name("test", "wrong", "Count: %d") == "Count: %d", "different conversion");
    check(i18n::name("test", "extra", "Extra") == "额外", "plain text without an English entry");
    check(i18n::name("test", "unknown", "Unknown") == "Unknown", "format without an English entry");
    std::printf("Locale formats: %d failed\n", failed);
    return failed ? 1 : 0;
}
