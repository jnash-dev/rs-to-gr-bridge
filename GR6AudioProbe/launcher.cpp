// Injector / launcher for GR6AudioProbe.dll
#define _WIN32_WINNT 0x0A00
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tlhelp32.h>
#include <shlwapi.h>
#include <string>
#include <vector>
#include <iostream>

std::wstring dllPathForExe() {
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    std::wstring result(path);
    const size_t slash = result.find_last_of(L"\\/");
    if (slash != std::wstring::npos) result.resize(slash);
    return result + L"\\GR6AudioProbe.dll";
}

DWORD findProcess(const std::wstring& name) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    PROCESSENTRY32W pe{};
    pe.dwSize = sizeof(pe);
    DWORD pid = 0;
    if (Process32FirstW(snap, &pe)) {
        do {
            if (_wcsicmp(pe.szExeFile, name.c_str()) == 0) {
                pid = pe.th32ProcessID;
                break;
            }
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return pid;
}

bool inject(DWORD pid, const std::wstring& dll) {
    HANDLE process = OpenProcess(
        PROCESS_CREATE_THREAD | PROCESS_VM_OPERATION | PROCESS_VM_WRITE |
            PROCESS_QUERY_INFORMATION,
        FALSE, pid);
    if (!process) {
        std::wcerr << L"OpenProcess failed: " << GetLastError() << L'\n';
        return false;
    }
    const SIZE_T bytes = (dll.size() + 1) * sizeof(wchar_t);
    LPVOID memory = VirtualAllocEx(process, nullptr, bytes,
                                   MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!memory) {
        std::wcerr << L"VirtualAllocEx failed: " << GetLastError() << L'\n';
        CloseHandle(process);
        return false;
    }
    if (!WriteProcessMemory(process, memory, dll.c_str(), bytes, nullptr)) {
        std::wcerr << L"WriteProcessMemory failed: " << GetLastError() << L'\n';
        VirtualFreeEx(process, memory, 0, MEM_RELEASE);
        CloseHandle(process);
        return false;
    }
    HANDLE thread = CreateRemoteThread(
        process, nullptr, 0,
        reinterpret_cast<LPTHREAD_START_ROUTINE>(LoadLibraryW), memory, 0,
        nullptr);
    if (!thread) {
        std::wcerr << L"CreateRemoteThread failed: " << GetLastError() << L'\n';
        VirtualFreeEx(process, memory, 0, MEM_RELEASE);
        CloseHandle(process);
        return false;
    }
    WaitForSingleObject(thread, 15000);
    CloseHandle(thread);
    VirtualFreeEx(process, memory, 0, MEM_RELEASE);
    CloseHandle(process);
    return true;
}

int wmain(int argc, wchar_t** argv) {
    const std::wstring dll = dllPathForExe();
    if (!PathFileExistsW(dll.c_str())) {
        std::wcerr << L"Missing DLL: " << dll << L'\n';
        return 1;
    }

    if (argc >= 2 && _wcsicmp(argv[1], L"inject") == 0) {
        DWORD pid = (argc >= 3) ? std::wcstoul(argv[2], nullptr, 10)
                                : findProcess(L"Guitar Rig 6.exe");
        if (!pid) {
            std::wcerr << L"Guitar Rig 6 not found.\n";
            return 1;
        }
        std::wcout << L"Injecting into pid " << pid << L'\n';
        return inject(pid, dll) ? 0 : 1;
    }

    // Default: launch a fresh Guitar Rig 6 with the probe already attached.
    const wchar_t* exe =
        L"C:\\Program Files\\Native Instruments\\Guitar Rig 6\\Guitar Rig 6.exe";
    if (!PathFileExistsW(exe)) {
        std::wcerr << L"Guitar Rig 6.exe not found.\n";
        return 1;
    }
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    std::wstring cmd = L"\"" + std::wstring(exe) + L"\"";
    std::vector<wchar_t> mutableCmd(cmd.begin(), cmd.end());
    mutableCmd.push_back(L'\0');
    if (!CreateProcessW(exe, mutableCmd.data(), nullptr, nullptr, FALSE,
                        CREATE_SUSPENDED, nullptr, nullptr, &si, &pi)) {
        std::wcerr << L"CreateProcess failed: " << GetLastError() << L'\n';
        return 1;
    }
    std::wcout << L"Started suspended pid " << pi.dwProcessId
               << L", injecting probe...\n";
    const bool ok = inject(pi.dwProcessId, dll);
    ResumeThread(pi.hThread);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    if (!ok) return 1;
    std::wcout << L"Probe injected. Check %TEMP%\\gr6_audio_probe.log\n";
    return 0;
}
