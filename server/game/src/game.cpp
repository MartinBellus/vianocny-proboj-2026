#include "game.h"
#include "map.h"
#include "shooter_bot.h"
#include "helper_classes.h"

using namespace std;

const char delimiter = '_';

expected<Game, unsigned> game_factory(vector<string> players, string map_path){
    auto map = decode_map(map_path);

    if(!map.has_value())
        return unexpected(1);

    vector<tuple<string, string, unsigned>> bots;
    for(auto& player : players){
        size_t delimiter_pos = player.find(delimiter);
        if(delimiter_pos == string::npos)
            return unexpected(2);
        data_stream player_data(player);
        string team_name;
        unsigned bot_id;
        getline(player_data, team_name, delimiter);
        player_data >> bot_id;

        bots.push_back({player, team_name, bot_id});
    }

    return Game(bots, map.value());
}