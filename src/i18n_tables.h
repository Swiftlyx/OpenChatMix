#pragma once

#include <array>

#include "i18n.h"

// The texts of one language in the order of Text; each language has a file of its own, i18n_<code>.cpp.
using TextTable = std::array<const wchar_t*, static_cast<size_t>(Text::Count)>;

constexpr bool IsComplete(const TextTable& table) {
    for (const wchar_t* text : table) {
        if (!text) {
            return false;
        }
    }
    return true;
}

extern const TextTable kEnglish;
extern const TextTable kUkrainian;
extern const TextTable kTurkish;
extern const TextTable kGerman;
extern const TextTable kSpanish;
extern const TextTable kPortuguese;
extern const TextTable kFrench;
extern const TextTable kItalian;
extern const TextTable kPolish;
extern const TextTable kRussian;
extern const TextTable kChinese;
extern const TextTable kJapanese;
extern const TextTable kKorean;
