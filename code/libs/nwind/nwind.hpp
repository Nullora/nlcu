#pragma once
#include <windows.h>
#include <chrono>
#include <cstdio>
#include <thread>
#include <iostream>
#include <winuser.h>
#include <colors.hpp>

namespace {
    struct N_HWND{
        HWND hwnd;
        std::string classname;
        std::string windowname;
    };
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
    inline N_HWND PrintWindowInfo(int delay = 3, HWND hwnd_in = nullptr){
        std::cout<<"> "<<clrs::cyan<<"[nwind]"<<clrs::reset<<" capture_delay = `" << delay << "` \n";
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
            std::printf(
                "> %.*s[nwind]%.*s "
                "%.*shwnd=%.*s%p "
                "%.*spid=%.*s%lu "
                "%.*sclass=%.*s%s "
                "%.*stitle=%.*s%s\n",
                static_cast<int>(clrs::cyan.size()),   clrs::cyan.data(),
                static_cast<int>(clrs::reset.size()),  clrs::reset.data(),
                static_cast<int>(clrs::yellow.size()), clrs::yellow.data(),
                static_cast<int>(clrs::reset.size()),  clrs::reset.data(),
                static_cast<void*>(hwnd),
                static_cast<int>(clrs::yellow.size()), clrs::yellow.data(),
                static_cast<int>(clrs::reset.size()),  clrs::reset.data(),
                static_cast<unsigned long>(pid),
                static_cast<int>(clrs::blue.size()),   clrs::blue.data(),
                static_cast<int>(clrs::reset.size()),  clrs::reset.data(),
                to_utf8(cls).c_str(),
                static_cast<int>(clrs::green.size()),  clrs::green.data(),
                static_cast<int>(clrs::reset.size()),  clrs::reset.data(),
                to_utf8(title).c_str()
            );

            return {hwnd, to_utf8(cls).c_str(), to_utf8(title).c_str()};
        }
        std::cout<<"no HWND? \n";
        return {nullptr};
    }
}
