#include "init.h"
#include "helper_classes.h"
#include<string>
#include<vector>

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
        cerr << "No map file specified in config, aborting" << endl;
        return unexpected(1);
    }

    int seed;
    if(data >> seed){
        // TODO replace with mt_random
        srand(seed);
    }else{
        // TODO replace with mt_random
        srand(time(NULL));
    }

    return game_factory(players, map_path);
}