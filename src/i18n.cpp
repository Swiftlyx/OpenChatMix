#include "i18n.h"

#include <cwchar>
#include <iterator>

#include "i18n_tables.h"

namespace {

struct Entry {
    LanguageInfo info;
    const TextTable* texts;
};

// In the order of Language.
constexpr Entry kLanguages[] = {
    {{L"en", L"English", L"en-US"}, &kEnglish},
    {{L"uk", L"Українська", L"uk-UA"}, &kUkrainian},
    {{L"tr", L"Türkçe", L"tr-TR"}, &kTurkish},
    {{L"de", L"Deutsch", L"de-DE"}, &kGerman},
    {{L"es", L"Español", L"es-ES"}, &kSpanish},
    {{L"pt", L"Português (Brasil)", L"pt-BR"}, &kPortuguese},
    {{L"fr", L"Français", L"fr-FR"}, &kFrench},
    {{L"it", L"Italiano", L"it-IT"}, &kItalian},
    {{L"pl", L"Polski", L"pl-PL"}, &kPolish},
    {{L"ru", L"Русский", L"ru-RU"}, &kRussian},
    {{L"zh", L"简体中文", L"zh-CN"}, &kChinese},
    {{L"ja", L"日本語", L"ja-JP"}, &kJapanese},
    {{L"ko", L"한국어", L"ko-KR"}, &kKorean},
};
static_assert(std::size(kLanguages) == static_cast<size_t>(Language::Count), "every Language needs an entry");

Language g_language = Language::English;

}  // namespace

const LanguageInfo& InfoOf(Language language) {
    return kLanguages[static_cast<size_t>(language)].info;
}

Language LanguageOf(const wchar_t* code) {
    for (size_t i = 0; i < std::size(kLanguages); ++i) {
        if (_wcsicmp(code, kLanguages[i].info.code) == 0) {
            return static_cast<Language>(i);
        }
    }
    return Language::English;
}

void SetLanguage(Language language) {
    g_language = language;
}

Language CurrentLanguage() {
    return g_language;
}

const wchar_t* T(Text text) {
    return (*kLanguages[static_cast<size_t>(g_language)].texts)[static_cast<size_t>(text)];
}
