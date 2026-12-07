#pragma once

#include <map>
#include <string>
#include <vector>

#include "json.h"
#include "settings.h"

// A setting an add-on program describes for the panel. The program carries the description as a resource:
// RCDATA "OPENCHATMIX_OPTIONS", UTF-8 JSON {"options": [...]}, each entry with "type" (section, switch, choice,
// multi, text, secret, search or hint), "key", "default", "label" and "hint" (a string, or an object of strings by
// language code such as "en", "uk", "tr"), "choices" ([{"value", "label"}]), "showIf" (the key of a switch that must
// be on) and, for multi, "query" (true: the program lists the choices) and "empty" (the label while none is ticked).
// A secret is a text such as a password: the panel masks it and the settings keep it encrypted for the Windows user;
// the program gets it in plain text. "screen": false beside "options" says the program draws nothing on the headset
// display, so it runs without one. Reading it loads the file as data only; none of its code runs.
//
// Choices a program lists, and the results of a search, come from running it with
// --openchatmix-query <key> [--openchatmix-text <typed text>] --openchatmix-language <code>; it answers on standard
// output with {"choices": [{"value", "label"}]} and may add "error". A multi option keeps the ticked values one per
// line; a search keeps the picked value under its key and its label under "<key>.label".
struct AddOnOption {
    enum class Kind { Section, Switch, Choice, Multi, Text, Secret, Search, Hint };

    struct Choice {
        std::wstring value;
        std::wstring label;
    };

    Kind kind = Kind::Hint;
    std::wstring key;
    std::wstring label;
    std::wstring hint;
    std::wstring fallback;  // The value until the user picks one; switches use "1" and "0".
    std::vector<Choice> choices;
    std::wstring showIf;
    bool query = false;
    std::wstring empty;
};

// What the program answered to a query.
struct AddOnQueryResult {
    std::wstring path;
    std::wstring key;
    std::wstring text;
    bool answered = false;
    std::vector<AddOnOption::Choice> choices;
    std::wstring error;
};

// The options of the add-on at path in the panel's language; empty when it describes none. Cached by the file's
// write time. UI thread only.
const std::vector<AddOnOption>& AddOnOptions(const std::wstring& path);
// Whether the add-on at path draws on the headset display: true unless its description says "screen": false.
// UI thread only.
bool AddOnNeedsScreen(const std::wstring& path);
std::wstring AddOnOptionValue(const AddOnSettings& addOn, const AddOnOption& option);
// A secret's value as the settings keep it, encrypted for the current Windows user (DPAPI), and back; empty stays
// empty, and a value that cannot be decrypted reads as empty.
std::wstring ProtectAddOnSecret(const std::wstring& plain);
std::wstring RevealAddOnSecret(const std::wstring& stored);
// The options the program starts with: the user's values, secrets decrypted. UI thread only.
std::map<std::wstring, std::wstring> AddOnLaunchOptions(const AddOnSettings& addOn);
// A text as add-ons give them, a string or an object of strings by language code: in the panel's language, else
// English, else any. UI thread only.
std::wstring AddOnText(const JsonValue* value);
bool AddOnOptionShown(const AddOnSettings& addOn, const std::vector<AddOnOption>& options, const AddOnOption& option);
// The options as the add-on gets them at its start, after --openchatmix-options: key=value pairs joined by ';',
// with '%', ';', '=', '"', '\' and control characters written as %XX.
std::wstring EncodeAddOnOptions(const std::map<std::wstring, std::wstring>& options);
// Runs the program to answer a query and waits for it, a few seconds at most; any thread.
AddOnQueryResult QueryAddOn(const std::wstring& path, const std::wstring& key, const std::wstring& text);
