#include "init.h"
#include<string>
#include<vector>

using namespace std;

Game init(runner::Status& res){
    data_stream data = runner::read(res);
    if(res != runner::Status::Ok){
        cerr << "Error initializing server, aborting" << endl;
        // TODO mozno len return Error
        exit(EXIT_FAILURE);
    }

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
        // TODO mozno len return Error
        exit(EXIT_FAILURE);
    }

    int seed;
    if(data >> seed){
        // TODO replace with mt_random
        srand(seed);
    }else{
        // TODO replace with mt_random
        srand(time(NULL));
    }

    Game game(players, map_path);

    return game;
}

void init_player(int player_ind, Game& g){
    // string player_name = g.players[player_ind];
    string player_name = "";
    data_stream payload;
    runner::sendCommand("TO PLAYER" , {player_name, "Player initialization."}, payload.str()); 
    runner::Status status;
}
