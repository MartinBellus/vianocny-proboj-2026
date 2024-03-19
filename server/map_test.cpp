#include "map.h"
#include <iostream>
#include <string>

using namespace std;

void Map::print() const{
    for(unsigned r = 0;r < height; r++){
        for(unsigned c = 0;c < width; c++){
            if(scoring_zones[r][c] > 0)
                cout << "\033[1;43m";
            switch (tiles[r][c]){
                case TileType::EMPTY:
                    cout << " ";
                    break;
                case TileType::WALL:
                    cout << "#";
                    break;
                case TileType::WATER:
                    cout << "~";
                    break;
                case TileType::BUSH:
                    cout << "B";
                    break;
            }
            cout << "\033[0m";
        }
        cout << endl;
    }
}

int main(){
    string filename;
    cin >> filename;
    auto map = decode_map(filename);

    if(!map.has_value()){
        cerr << "Error: " << map.error() << endl;
        return 1;
    }

    cout << "Map decoded successfully" << endl;
    map.value().print();
}