#include "http/httplib.h"
#include "lcu.hpp"
#include "fsys/fsys.hpp"
#include "nwind/nwind.hpp"
#include "ntfy/ntfy.hpp"
#include "colors.hpp"

#include <chrono>
#include <filesystem>
#include <memory>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <windows.h>
#include <winuser.h>


//for colors and all ..
void enable_ansi_windows() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;
    DWORD mode = 0;
    if (!GetConsoleMode(hOut, &mode)) return;
    SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}


int main(int argc, char* argv[]) {
    enable_ansi_windows();
    //commands. when i add more ill tidy it up and make it a switch.
    std::atomic<bool> notifs{false};
    if (argc >= 2 && std::string_view{argv[1]} == "ntfy") {
        notifs.store(true, std::memory_order_release);
        std::cout << clrs::cyan <<"> [NLCU] "
            << clrs::reset << "Notif mode. topic_mode: `"
            <<clrs::yellow <<fsys::ImportRawFile("data/ntfy.n")<<"` \n";
    }else{
        std::cout << "> " << clrs::cyan << "[NLCU]" << clrs::reset << " Core mode.\n";
    }
    if(argc >= 3 && std::string_view{argv[1]} == "ntfylobby"){
        fsys::NewFile("data/ntfy.n", argv[2]); //completely overwrites data/ntfy.n with the new data
        std::cout << clrs::bold << clrs::yellow << "Loaded lobby" << clrs::reset
            << " `" << argv[2] << "` from `data/ntfy.n`\n";
        return 0;
    }

    ntfy::Client ntfy{notifs};
    N_HWND n_lolwind = nwind::PrintWindowInfo(0, FindWindowW(L"RCLIENT", L"League of Legends")); //prints window data. PrintWindowInfo returns the HWND in N_HWND\
    along with classname and windowname.

    //check if we found the client
    if(n_lolwind.classname != "RCLIENT" || n_lolwind.windowname!= "League of Legends"){
        std::cout << clrs::red << "[ERR] League client not found." << clrs::reset
            << " Please open it then run NLCU again.\n";
        return 0;
    }
    HWND lolwind = n_lolwind.hwnd;
    const fs::path lockfile_path = "C:\\Riot Games\\League of Legends\\lockfile";

    std::string ntfy_url = "https://ntfy.sh/";
    ntfy_url += fsys::ImportRawFile("data/ntfy.n"); //import lobby code from "data/ntfy.n"

    std::unordered_map<STATE, bool> bools;
    lcu::adjust_flags({}, bools);
    HWND currentfocus; //to save current foreground window and compare later

    auto make_client = [](const LockfileInfo& lock) {
        auto client = std::make_unique<httplib::SSLClient>("127.0.0.1", lock.port);
        client->enable_server_certificate_verification(false);
        client->set_connection_timeout(1, 500000);
        client->set_read_timeout(1, 500000);
        return client;
    };
    std::optional<LockfileInfo> current_lock;
    std::optional<LockfileInfo> lock;
    std::unique_ptr<httplib::SSLClient> cli;
    std::optional<std::string> phase;
    int refresh_ms = 100;

    ntfy.notify(ntfy_url, "Notifs on. \n");
    if(notifs)std::cout << "> " << clrs::cyan << "[ntfy]" << clrs::reset
              << " ntfy_url: " << clrs::blue << ntfy_url << clrs::reset << "\n";


    while (true) {
        //not that big of a deal to read the lockfile from disk every 100ms. (idk if what im saying is true i think im bullshitting but wtv)
        lock = lcu::read_lockfile(lockfile_path);
        if (!lock) {
            current_lock.reset();
            cli.reset();
            std::this_thread::sleep_for(std::chrono::seconds(5));
            continue;
        }
        //only make a new client if the lockfile changed, much lighter than what i used to have
        if (!cli || !current_lock || *lock != *current_lock) {
            current_lock = *lock;
            cli = make_client(*current_lock);
            continue; //continue to recheck and make sure it actually worked, prob extra but more defense never hurts
        }

        phase = lcu::get_gameflow_phase(*cli, *lock);
        if (!phase) {
            std::this_thread::sleep_for(std::chrono::seconds(5));
            continue;
        }

        if (*phase == "ReadyCheck" && !bools[STATE::READY]) {
            if (lcu::accept_match(*cli, *lock)) {
                currentfocus = GetForegroundWindow();
                if(currentfocus!=lolwind) //doesnt care if currentfocus is null as long as its not league client
                    ShowWindow(lolwind, SW_FORCEMINIMIZE);
                std::cout << "> " << clrs::green << "Accepted match." << clrs::reset << "\n"
                          << "> " << clrs::yellow << "[dbug]" << clrs::reset
                          << " refresh_ms: " << refresh_ms << "\n";
                lcu::adjust_flags({STATE::READY}, bools);
                ntfy.notify(ntfy_url, "Accepted match. \n");
                continue;
            }
        }
        if(*phase == "ChampSelect" && !bools[STATE::CHAMPSELECT]){
            currentfocus = GetForegroundWindow();
            if(currentfocus!=lolwind)
                ShowWindow(lolwind, SW_FORCEMINIMIZE);
            refresh_ms = 2000;
            std::cout << "> " << clrs::bold << clrs::yellow << "ChampSelect." << clrs::reset << "\n"
                      << "> " << clrs::yellow << "[dbug]" << clrs::reset
                      << " refresh_ms: " << refresh_ms << "\n";
            lcu::adjust_flags({STATE::CHAMPSELECT}, bools);
            ntfy.notify(ntfy_url, "In champ select. \n");
            continue; //honestly i dont understand what continue does here bro, it skips the sleep_for, so setting the time to 2000ms \
            is useless since its skipping the wait already. wtvr bro fuck this
        }
        if(*phase == "InProgress" && !bools[STATE::INGAME]){
            //if in game slowdown cz we dont need to check that much but still 5sec cz when i go next ill instaqueue like an animal
            refresh_ms = 5000;
            std::cout << "> " << clrs::green << "Game started. Logging.." << clrs::reset << "\n"
                      << "> " << clrs::yellow << "[dbug]" << clrs::reset
                      << " refresh_ms: " << refresh_ms << "\n";
            lcu::adjust_flags({STATE::INGAME}, bools);
            ntfy.notify(ntfy_url, "Entered game. \n");
        }
        if(*phase == "Matchmaking" && !bools[STATE::MATCHMAKING]){
            lcu::adjust_flags({STATE::MATCHMAKING}, bools);
            refresh_ms = 10; //quick so we insta accept like gods
            std::cout << "> " << clrs::blue << "Queuing..." << clrs::reset << "\n"
                      << "> " << clrs::yellow << "[dbug]" << clrs::reset
                      << " refresh_ms: " << refresh_ms << "\n";
            ntfy.notify(ntfy_url, "Queuing... \n");
        }
        if(*phase == "Lobby" && !bools[STATE::LOBBY]){
            lcu::adjust_flags({STATE::LOBBY}, bools);
            refresh_ms = 1000; //not that quick cz we dont gaf that much until we queue.
            std::cout << "> " << clrs::blue << "In lobby." << clrs::reset << "\n"
                      << "> " << clrs::yellow << "[dbug]" << clrs::reset
                      << " refresh_ms: " << refresh_ms << "\n";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(refresh_ms));
    }

    return 0;
}
