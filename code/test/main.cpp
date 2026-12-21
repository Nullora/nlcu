//this is testing code. we use this file for verification / function testing.
#include"nwind/nwind.hpp"

int main() {
    HWND hwnd = nwind::PrintWindowInfo(5);
    HWND hwnd2 = nwind::PrintWindowInfo(0, FindWindowW(L"RCLIENT", L"League of Legends"));
    std::cout<<"3 seconds till force maximize. \n";
    std::this_thread::sleep_for(std::chrono::seconds(3));
    HWND currentHwnd = GetForegroundWindow();
    if(hwnd != currentHwnd){
        SetForegroundWindow(hwnd); //this to maximize, not ShowWindow(hwnd, SW_RESTORE) as i previously thought lol
    }else{
        ShowWindow(hwnd, SW_FORCEMINIMIZE); //this to minimize.
    }
}

//last test conducted: is FindWindowW() actually finding the league client or finding a helper process?
//result: it finds the league client correctly. i was suspecting a wrong class name or window title but it works ! :3
