#include "map.h"
#include "init.h"
#include "marshall.h"
#include "protocol.h"
#include <iostream>
#include <string>

using namespace std;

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

int main(){
    auto g = init();

    if(!g.has_value()){
        cerr << "Error: " << g.error() << endl;
        return 1;
    }

    Map map = g.value().map;

    cerr << "Map decoded successfully" << endl;
    map.print();

    cerr << "Map marshalled:\n" << observer::marshall_map(map) << endl;
    runner::sendCommand("TO OBSERVER", observer::marshall_map(map));
    runner::sendCommand("END");
}