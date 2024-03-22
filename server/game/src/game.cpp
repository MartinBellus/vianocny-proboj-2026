#include "game.h"
#include "map.h"
#include "shooter_bot.h"

using namespace std;

expected<Game, unsigned> game_factory(vector<string> players, string map_path){
    auto map = decode_map(map_path);

    if(!map.has_value())
        return unexpected(1);

    vector<Bot*> bots;
    for(auto& player : players){
        unsigned bot_id = 0;
        unsigned short owner_id = 0;
        Point position(0,0);

        // TODO split with delimiters

        bots.push_back(new ShooterBot(player, bot_id, owner_id, position));
    }

    return Game(bots, map.value());
}