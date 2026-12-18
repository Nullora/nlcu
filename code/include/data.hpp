#include "pugi/pugixml.hpp"
#include<unordered_map>
#include<string>

enum class ROLE{
    JUNGLE,
    TOP,
    MID,
    BOT,
    SUPP
};

struct Game{
    std::string champ_name;
    std::string champ_id;
    ROLE role;
};

struct HistoricalStats{
    std::unordered_map<int, int> games_per_year; //games_per_year[year] -> amount of games.
    std::unordered_map<int, Game> game_map; //game_map[game_number] -> game struct. cap of "game_number" is "amount of games" from games_per_year[year]
};

namespace data{
    inline Game getGame(int year, int gameNumber){
        return {};
    }
    inline bool saveGame(const Game& game){
        return false;
    }
}
