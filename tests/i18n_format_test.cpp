// Kerosene - test the locale loader with two in-memory files.
//
//   cl /std:c++17 /EHsc /MT /utf-8 /W4 /WX /wd4324 /D_CRT_SECURE_NO_WARNINGS /Isrc /Isdk\vicehook\inc tests\i18n_format_test.cpp
#define NOMINMAX
#define VICEHOOK_BUILDING
#include "../src/i18n.cpp"

#include <cstdio>

struct Text {
    const char* source;
    const char* translation;
    bool useTranslation;
};
static const Text texts[] = {
    {"%d outfit slots", "服装栏位", false},
    {"Body Shape: %s", "体型：%s", true},
    {"%d%%", "", false},
    {"Label: %s", "标签", false},
    {"Save 20%off", "Spare 20 Prozent", true},
    {"Save 20%off!", "Spare 20%", true},
    {"Load 2%dkg", "Gewicht", true},
    {"Level %*d", "Stufe %*s", false},
    {"Number %.*f", "Zahl %f", false},
    {"Rate %*.*f", "Wert %*.*f", true},
    {"%02d slots", "%d Plätze", false},
    {"%s: %d", "%d %s", false},
    {"%lld coins", "%ld Münzen", false},
    {"%d files", "%d Dateien", true},
    {"%n example", "%n", false},
    {"%d left", "%d %*s", false},
    {"Progress: %d%%", "Fortschritt: %d%%", true},
    {"Price 15%off", "优惠 %d", false},
    {"Sale 20%off", "Spare 20%n", false},
    {"Level %*.*f", "Stufe", false},
    {"Save 20%off now", "20% sparen", true},
    {"Save 20%off on %d items", "省两成", false},
    {"%sfoo", "测试", false},
    {"Room 2%d", "房间", false},
    {"Level 3%lld", "等级", false},
    {"Save 20%off today", "省两成 %s", false},
    {"Charge 10%%", "收费", false},
};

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
    const bool english = path == L"locales\\en-US.ini";
    if (!english && path != L"locales\\zh-CN.ini") return {};
    std::vector<std::string> lines;
    for (const Text& t : texts)
        lines.push_back(i18n::textKey(t.source) + "=" + (english ? t.source : t.translation));
    lines.push_back(english ? "name.test.partial=%d of %d" : "name.test.partial=共 %d 个");
    lines.push_back(english ? "name.test.percent=Save 20% off" : "name.test.percent=省两成");
    lines.push_back(english ? "name.test.literal=100% is enough" : "name.test.literal=足够了");
    lines.push_back(english ? "name.test.wrong=Count: %d" : "name.test.wrong=数量：%s");
    if (!english) {
        lines.push_back("name.test.extra=额外");
        lines.push_back("name.test.unknown=%d");
    }
    return lines;
}
}  // namespace util

int main() {
    int checks = 0, failed = 0;
    auto check = [&](bool ok, const char* what) {
        ++checks;
        if (!ok) { std::printf("FAIL  %s\n", what); ++failed; }
    };
    i18n::setLanguage("zh-CN");
    for (const Text& t : texts)
        check(i18n::tr(t.source) == (t.useTranslation ? t.translation : t.source), t.source);
    check(i18n::name("test", "partial", "%d of %d") == "%d of %d", "one of two counts missing");
    check(i18n::name("test", "percent", "Save 20% off") == "省两成", "percent followed by a space");
    check(i18n::name("test", "literal", "100% is enough") == "足够了", "percent in prose");
    check(i18n::name("test", "wrong", "Count: %d") == "Count: %d", "different conversion");
    check(i18n::name("test", "extra", "Extra") == "额外", "plain text without an English entry");
    check(i18n::name("test", "unknown", "Unknown") == "Unknown", "format without an English entry");
    check(i18n::trFormat("Load 2%dkg") == "Load 2%dkg", "format after a digit and before a unit");
    check(i18n::trFormat("Save 20%off!") == "Save 20%off!", "display-only translation used as a format");
    check(i18n::trFormat("%d files") == "%d Dateien", "translated format");
    i18n::setLanguage("en-US");
    check(i18n::tr("Save 20%off") == "Save 20%off", "clear labels on language change");
    i18n::setLanguage("zh-CN");
    check(i18n::tr("Save 20%off") == "Spare 20 Prozent", "reload labels");
    std::printf("Locale formats: %d checks, %d failed\n", checks, failed);
    return failed ? 1 : 0;
}
