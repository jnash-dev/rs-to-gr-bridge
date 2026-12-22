// GR6Bridge - starts GR6VSTHost.exe with retries and keeps its windows on
// the second monitor (the LG display).
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Monitor {
    RECT rect;
};

BOOL CALLBACK enumMonitors(HMONITOR, HDC, LPRECT rect, LPARAM data) {
    reinterpret_cast<std::vector<Monitor> *>(data)->push_back({*rect});
    return TRUE;
}

RECT targetMonitor() {
    std::vector<Monitor> monitors;
    EnumDisplayMonitors(nullptr, nullptr, enumMonitors, reinterpret_cast<LPARAM>(&monitors));
    if (monitors.empty())
        return {0, 0, 1920, 1080};
    // The secondary (LG) monitor is the one whose origin is not 0,0.
    for (const auto &monitor : monitors) {
        if (monitor.rect.left != 0 || monitor.rect.top != 0) {
            return monitor.rect;
        }
    }
    return monitors.size() > 1 ? monitors[1].rect : monitors[0].rect;
}

void moveWindows(DWORD pid, const RECT &target) {
    struct Context {
        DWORD pid;
        RECT target;
    };
    Context ctx{pid, target};
    EnumWindows(
        [](HWND hwnd, LPARAM data) -> BOOL {
            auto *c = reinterpret_cast<Context *>(data);
            DWORD windowPid = 0;
            GetWindowThreadProcessId(hwnd, &windowPid);
            if (windowPid != c->pid || !IsWindowVisible(hwnd))
                return TRUE;
            wchar_t title[256]{};
            if (GetWindowTextW(hwnd, title, 256) == 0)
                return TRUE;
            RECT r{};
            if (!GetWindowRect(hwnd, &r))
                return TRUE;
            const int width = r.right - r.left;
            const int height = r.bottom - r.top;
            if (width < 200 || height < 200)
                return TRUE;
            if (r.left >= c->target.left && r.right <= c->target.right + 10)
                return TRUE;
            SetWindowPos(hwnd, nullptr, c->target.left + 40, c->target.top + 40, width, height,
                         SWP_NOZORDER | SWP_NOACTIVATE);
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));
}

bool processAlive(HANDLE handle) {
    DWORD code = 0;
    return GetExitCodeProcess(handle, &code) && code == STILL_ACTIVE;
}

} // namespace

int wmain() {
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    std::wstring exe(path);
    const size_t slash = exe.find_last_of(L"\\/");
    if (slash != std::wstring::npos)
        exe.resize(slash);
    exe += L"\\GR6VSTHost.exe";

    if (GetFileAttributesW(exe.c_str()) == INVALID_FILE_ATTRIBUTES) {
        std::wcerr << L"GR6VSTHost.exe not found next to GR6Bridge.exe.\n";
        return 1;
    }

    const RECT target = targetMonitor();
    std::wcout << L"Starting Guitar Rig 6 bridge on monitor at " << target.left << L',' << target.top << L'\n';

    for (int attempt = 1; attempt <= 6; ++attempt) {
        std::wstring command = L"\"" + exe + L"\"";
        std::vector<wchar_t> mutableCommand(command.begin(), command.end());
        mutableCommand.push_back(L'\0');
        STARTUPINFOW si{};
        si.cb = sizeof(si);
        PROCESS_INFORMATION pi{};
        if (!CreateProcessW(exe.c_str(), mutableCommand.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si,
                            &pi)) {
            std::wcerr << L"CreateProcess failed: " << GetLastError() << L'\n';
            return 1;
        }

        if (WaitForSingleObject(pi.hProcess, 10000) == WAIT_TIMEOUT && processAlive(pi.hProcess)) {
            std::wcout << L"Guitar Rig bridge running (pid " << pi.dwProcessId << L").\n";
            int ticks = 0;
            while (processAlive(pi.hProcess)) {
                if (++ticks > 5)
                    moveWindows(pi.dwProcessId, target);
                Sleep(1000);
            }
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
            return 0;
        }

        std::wcerr << L"Startup attempt " << attempt << L" failed; retrying.\n";
        DWORD code = 0;
        GetExitCodeProcess(pi.hProcess, &code);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        if (attempt < 6)
            Sleep(4000);
    }

    std::wcerr << L"Could not start Guitar Rig 6 after 6 attempts.\n";
    return 1;
}
