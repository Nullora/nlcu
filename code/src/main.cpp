#include "http/httplib.h"
#include "lcu.hpp"
#include "fsys/fsys.hpp"
#include "nwind/nwind.hpp"

#include <chrono>
#include <filesystem>
#include <memory>
#include <thread>
#include <unordered_map>
#include <windows.h>
#include <winuser.h>



//wont use inputs till rly needed
int main(int argc, char* argv[]) {
    HWND lolwind = nwind::PrintWindowInfo(0, FindWindowW(L"RCLIENT", L"League of Legends")); //prints window data. PrintWindowInfo returns the HWND
    fs::path lockfile_path = "C:\\Riot Games\\League of Legends\\lockfile";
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
                std::cout << "> Accepted match. \n> [dbug] refresh_ms: " << refresh_ms << "\n";
                lcu::adjust_flags({STATE::READY}, bools);
                continue;
            }
        }
        if(*phase == "ChampSelect" && !bools[STATE::CHAMPSELECT]){
            currentfocus = GetForegroundWindow();
            if(currentfocus!=lolwind)
                ShowWindow(lolwind, SW_FORCEMINIMIZE);
            refresh_ms = 2000;
            std::cout << "> ChampSelect.\n> [dbug] refresh_ms: " << refresh_ms << "\n";
            lcu::adjust_flags({STATE::CHAMPSELECT}, bools);
            continue;
        }
        if(*phase == "InProgress" && !bools[STATE::INGAME]){
            //if in game slowdown cz we dont need to check that much but still 5sec cz when i go next ill instaqueue like an animal
            refresh_ms = 5000;
            std::cout<<"> Game started. Logging.. \n> [dbug] refresh_ms: " << refresh_ms << "\n";
            lcu::adjust_flags({STATE::INGAME}, bools);
        }
        if(*phase == "Matchmaking" && !bools[STATE::MATCHMAKING]){
            lcu::adjust_flags({STATE::MATCHMAKING}, bools);
            refresh_ms = 10; //quick so we insta accept like gods
            std::cout << "> Queuing...\n> [dbug] refresh_ms: " << refresh_ms << "\n";
        }
        if(*phase == "Lobby" && !bools[STATE::LOBBY]){
            lcu::adjust_flags({STATE::LOBBY}, bools);
            refresh_ms = 1000; //not that quick cz we dont gaf that much until we queue.
            std::cout<<"> In lobby. \n> [dbug] refresh_ms: " << refresh_ms << "\n";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(refresh_ms));
    }

    return 0;
}
