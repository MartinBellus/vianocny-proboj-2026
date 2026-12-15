#include "init.h"
#include "helper_classes.h"
#include <ctime>
#include <string>
#include <vector>

using namespace std;

expected<Game, unsigned> init(){
    runner::Status res;
    data_stream data = runner::read(res);

    vector<string> players;
    string _players, player;
    getline(data, _players);
    data_stream raw_players(_players);

    while(raw_players >> player){
        players.push_back(player);
    }

    string map_path;

    if(!(data >> map_path)){
        cerr << "No map file specified in games.json, aborting" << endl;
        return unexpected(1);
    }

    int turn_limit;

    if(!(data >> turn_limit)){
        cerr << "No turn limit specified in games.json, aborting" << endl;
        return unexpected(1);
    }

    int seed;
    if(!(data >> seed)){
        seed = time(NULL);
    }

    return game_factory(players, map_path, turn_limit, seed);
}