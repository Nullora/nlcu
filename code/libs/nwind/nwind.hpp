#include <windows.h>
#include <chrono>
#include <cstdio>
#include <thread>
#include <iostream>
#include <winuser.h>

namespace {
    std::string to_utf8(const wchar_t* s) { //helper function (ai generated ngl)
        if (!s || !*s) return {};
        int n = WideCharToMultiByte(CP_UTF8, 0, s, -1, nullptr, 0, nullptr, nullptr);
        if (n <= 0) return {};
        std::string out(static_cast<size_t>(n - 1), '\0');
        WideCharToMultiByte(CP_UTF8, 0, s, -1, out.data(), n, nullptr, nullptr);
        return out;
    }
}

namespace nwind{
    inline HWND PrintWindowInfo(int delay = 3, HWND hwnd_in = nullptr){
        std::cout<<"> [nwind] capture_delay = `" << delay << "` \n";
        SetConsoleOutputCP(CP_UTF8);
        std::this_thread::sleep_for(std::chrono::seconds(delay)); // delay to focus league window
        HWND hwnd = nullptr;
        if(hwnd_in) {hwnd = hwnd_in;}
        else{
            hwnd = GetForegroundWindow();
        }
        if (hwnd) {
            wchar_t cls[256]{};
            wchar_t title[256]{};
            DWORD pid = 0;

            GetClassNameW(hwnd, cls, 256);
            GetWindowTextW(hwnd, title, 256);
            GetWindowThreadProcessId(hwnd, &pid);

            //this bs line is also ai
            std::printf("> [nwind] hwnd=%p pid=%lu class=%s title=%s\n", static_cast<void*>(hwnd), static_cast<unsigned long>(pid), to_utf8(cls).c_str(), to_utf8(title).c_str());
            return hwnd;
        }
        std::cout<<"no HWND? \n";
        return nullptr;
    }
}
