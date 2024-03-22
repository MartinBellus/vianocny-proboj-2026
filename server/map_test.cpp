#include "map.h"
#include "init.h"
#include "marshall.h"
#include "protocol.h"
#include <iostream>
#include <string>

using namespace std;

/// @warning THIS IS TEST IMPLEMENTATION
void Map::print() const{
    for(unsigned r = 0;r < height; r++){
        for(unsigned c = 0;c < width; c++){
            if(scoring_zones[r][c] > 0)
                cerr << "\033[1;43m";
            switch (tiles[r][c]){
                case TileType::EMPTY:
                    cerr << " ";
                    break;
                case TileType::WALL:
                    cerr << "#";
                    break;
                case TileType::WATER:
                    cerr << "~";
                    break;
                case TileType::BUSH:
                    cerr << "B";
                    break;
            }
            cerr << "\033[0m";
        }
        cerr << endl;
    }
}

/// @warning THIS IS TEST IMPLEMENTATION
void Game::run(){
    runner.init_observer(map, bots);
    for(auto i : bots){
        runner.init_player(i, map);
    }
    map.print();
    runner::sendCommand("END");
}

int main(){
    auto _g = init();

    if(!_g.has_value()){
        cerr << "Error: " << _g.error() << endl;
        return 1;
    }
    Game g = _g.value();

    g.run();
}