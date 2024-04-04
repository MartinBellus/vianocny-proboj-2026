#include <map>
#include <vector>
#include <expected>
#include <fstream>
#include "bmp_decode.h"
#include "map.h"
#include "tile.h"
#include "colors.h"


using namespace std;

expected<pair<TileType, int>, unsigned> decode_tile(const Pixel &p){
    auto it = color_map.find(p);
    if(it == color_map.end()){
        cerr << "Invalid color: " << (int) p.R << " " << (int) p.G << " " << (int) p.B << endl;
        return unexpected(42);
    }
    return it->second;
}

expected<Map, unsigned> decode_map(string filename){
    auto pixels = read_bmp(filename);
    
    if(!pixels.has_value()){
        return unexpected(pixels.error());
    }

    unsigned width = pixels.value()[0].size(), height = pixels.value().size();

    Map ret(width, height);
    vector<pair<Point, int>> zone_positions, spawn_positions; 

    for(unsigned r = 0;r < height; r++){
        for(unsigned c = 0;c < width; c++){
            auto tile = decode_tile(pixels.value()[r][c]);
            if(!tile.has_value()){
                return unexpected(tile.error());
            }
            ret.tiles[r][c] = tile.value().first;
            switch(tile.value().first){
                case TileType::ZONE:
                    zone_positions.push_back({Point(c, r), tile.value().second});
                    break;
                case TileType::SPAWN:
                    spawn_positions.push_back({Point(c, r), tile.value().second});
                    break;
                default:
                    break;
            }
        }
    }
    return ret;
}