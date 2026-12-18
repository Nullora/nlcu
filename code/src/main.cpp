#include "http/httplib.h"
#include "lcu.hpp"
#include "fsys/fsys.hpp"

#include <chrono>
#include <filesystem>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <unordered_map>




int main() {
    fs::path lockfile_path = "C:\\Riot Games\\League of Legends\\lockfile";
    std::cout << "> Lockfile dest: " << lockfile_path.string() << "\n";
    std::unordered_map<STATE, bool> bools;
    lcu::adjust_flags({}, bools); //0out flags
    std::string raw_games = fsys::ImportRawFile("data/games.n");
    int games = 0;
    try{
        games = std::stoi(raw_games);
    }catch(const std::invalid_argument&){
        std::cout<<"corrupt/new data file. fixing: `" << raw_games<<"` \n";
        games = 0;
    }catch(const std::out_of_range&){
        std::cerr << "Integer out of range: `" << raw_games << "`\n";
        games = 0;
    }
    fsys::NewFile("data/games.n", std::to_string(games));

    auto make_client = [](const LockfileInfo& lock) {
        auto client = std::make_unique<httplib::SSLClient>("127.0.0.1", lock.port);
        client->enable_server_certificate_verification(false);
        client->set_connection_timeout(1, 500000);
        client->set_read_timeout(1, 500000);
        return client;
    };
    std::optional<LockfileInfo> current_lock;
    std::unique_ptr<httplib::SSLClient> cli;

    while (true) {
        //not that big of a deal to read the lockfile from disk every 100ms. (idk if what im saying is true i think im bullshitting but wtv)
        auto lock = lcu::read_lockfile(lockfile_path);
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

        auto phase = lcu::get_gameflow_phase(*cli, *lock);
        if (!phase) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            continue;
        }

        if (*phase == "ReadyCheck" && !bools[STATE::READY]) {
            if (lcu::accept_match(*cli, *lock)) {
                std::cout << "> Accepted match.\n";
                lcu::adjust_flags({STATE::READY}, bools);
                continue;
            }
        }
        if(*phase == "ChampSelect" && !bools[STATE::CHAMPSELECT]){
            std::cout << "> ChampSelect. \n";
            lcu::adjust_flags({STATE::CHAMPSELECT}, bools);
            continue;
        }
        if(*phase == "InProgress" && !bools[STATE::INGAME]){
            std::cout<<"> Game started. Logging.. \n";
            lcu::adjust_flags({STATE::INGAME}, bools);
            games += 1;
            fsys::NewFile("data/games.n", std::to_string(games)); // we dont have a fancy way \
            of quitting the program yet so we have to save every change on the spot instead of waiting till the end, unless theres a way to \
            detect a cli interrupt and do one last thing before actually quitting
        }
        if(*phase == "Matchmaking" && !bools[STATE::MATCHMAKING]){
            lcu::adjust_flags({STATE::MATCHMAKING}, bools);
            std::cout << "> Queuing... \n";
            std::cout << "  -------- Stat Checkup: -------(this is not persistent. it only logs the current session, aka as long the program is running)\n";
            std::cout << "      - Games played this session: "<<games<<"\n"; //guys i didnt use std::endl cz its slightly slower than \n ik im edgy and cool dont tell me :3
            std::cout << "      - Wins:  \n"; // not added yet, idk how to check for game result without using riot servers and needing their bs api key
            std::cout << "      - Losses: \n";
        }
        if(*phase == "Lobby" && !bools[STATE::LOBBY]){
            lcu::adjust_flags({STATE::LOBBY}, bools);
            std::cout<<"> In lobby. \n";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100)); //needs to be smooth thus why such little time. i picked c++ for a reason i dont need a python script running for 12 hours and slowing down my shit
    }

    return 0;
}
