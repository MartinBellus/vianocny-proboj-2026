#include <random>
#include <algorithm>

#include "game.h"
#include "map.h"
#include "shooter_bot.h"
#include "helper_classes.h"

using namespace std;

Game::Game(const vector<std::tuple<std::string, std::string, unsigned>> &bot_names, const Map& map)
    : map(map), bot_positions(map.get_width(), map.get_height()), runner(Runner()){

        std::map<std::string, PlayerID> player_ids;
        
        unsigned player_ctr = 0;
        
        for(auto& [bot, owner, id] : bot_names){
            if(player_ids.find(owner) == player_ids.end()){
                player_ids[owner] = player_ctr++;
            }

            dead_bots.push(DeadBot(id, player_ids[owner], bot, owner, 0));
            
        }

        for(auto& [player, id]: player_ids){
            players[id] = Player(id, player);
        }

}

void Game::tick(){
    
}

expected<Game, unsigned> game_factory(vector<string> players, string map_path){
    const char delimiter = '_';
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