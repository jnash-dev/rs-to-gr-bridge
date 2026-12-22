#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <objbase.h>
#include <iostream>
#include <string>

typedef HRESULT(STDAPICALLTYPE *GetClassObjectFn)(REFCLSID, REFIID, void **);

int wmain() {
    const wchar_t *dllPath = L"C:\\Program Files (x86)\\ASIO4ALL v2\\asio4all64.dll";
    HMODULE mod = LoadLibraryW(dllPath);
    if (!mod) {
        std::wcerr << L"LoadLibrary failed " << GetLastError() << L'\n';
        return 1;
    }
    auto fn = reinterpret_cast<GetClassObjectFn>(GetProcAddress(mod, "DllGetClassObject"));
    if (!fn) {
        std::wcerr << L"no DllGetClassObject\n";
        return 1;
    }
    CLSID clsid;
    CLSIDFromString(L"{232685C6-6548-49D8-846D-4141A3EF7560}", &clsid);

    const wchar_t *candidates[] = {
        L"{1367576A-ECE6-4F61-91B6-832BB93CA5D8}",
        L"{5A756621-BE03-11D1-A507-0000F8A0C9D8}",
        L"{5A756620-BE03-11D1-A507-0000F8A0C9D8}",
        L"{00000000-0000-0000-C000-000000000046}", // IID_IUnknown
    };
    for (auto s : candidates) {
        IID iid;
        CLSIDFromString(s, &iid);
        void *obj = nullptr;
        HRESULT hr = fn(clsid, iid, &obj);
        wchar_t buf[64]{};
        StringFromGUID2(iid, buf, 64);
        std::wcout << L"iid=" << buf << L" hr=0x" << std::hex << (unsigned)hr << L'\n';
        if (SUCCEEDED(hr) && obj) {
            std::wcout << L"  SUCCESS obj=" << obj << L'\n';
            // QueryInterface for IUnknown to confirm it is COM
            IUnknown *unk = reinterpret_cast<IUnknown *>(obj);
            unk->Release();
        }
    }
    FreeLibrary(mod);
    return 0;
}
