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

int main(){
    auto _g = init();

    if(!_g.has_value()){
        cerr << "Error: " << _g.error() << endl;
        return 1;
    }
    Game g = _g.value();
    g.run();
    for(int i = 0;i < 20;i++)
        g.tick();
    runner::sendCommand("END");
    while(1);
}