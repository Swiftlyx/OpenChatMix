#pragma once

#include <functional>
#include <string>
#include <vector>

#include <windows.h>

struct ProcessApp {
    std::wstring exe;   // File name, e.g. "Discord.exe".
    std::wstring path;  // Full image path; may be empty.
    DWORD pid = 0;      // Process that owns an audio session; 0 when unknown.
};

// Human-readable name from the version resource (FileDescription), or the file name without extension.
std::wstring AppDisplayName(const std::wstring& path, const std::wstring& exe);

// Where a default chat app (Discord, the Xbox party chat) is installed; empty when it isn't or the app
// is not one of them.
std::wstring InstalledAppPath(const std::wstring& exe);

// Processes that own a visible top-level window, as listed in Alt+Tab.
std::vector<ProcessApp> WindowedApps();

std::wstring FileNameOf(const std::wstring& path);

// The roots of the processes that belong to an app: a process started by another one of the same app, such as a
// browser's helper or the copy a portable app unpacks, is part of its root's tree. More than one root runs when the
// app runs more than once, or when its program hosts other things too, e.g. powershell.exe.
std::vector<DWORD> RootProcesses(const std::function<bool(DWORD pid, const std::wstring& exe)>& belongs);
// The same for the processes of one program, by its file name.
std::vector<DWORD> RootProcesses(const std::wstring& exe);

// Opens a folder or a web address. explorer.exe needs no COM apartment, unlike ShellExecute on the MTA threads of
// OpenChatMix.
void OpenWithExplorer(const std::wstring& target);
