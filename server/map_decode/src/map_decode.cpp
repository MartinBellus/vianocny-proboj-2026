#include <map>
#include <vector>
#include <expected>
#include <fstream>
#include "bmp_decode.h"
#include "map.h"
#include "tile.h"


using namespace std;


/// @brief Map of pixels (R, G, B) to tile types and scores
std::map<Pixel, std::pair<TileType, int>> tile_map = {
    {{0, 0, 0}, {TileType::WALL, 0}},
    {{0 , 0, 255}, {TileType::WATER, 0}},
    {{0, 255, 0}, {TileType::BUSH, 0}},
    {{255, 0, 0}, {TileType::EMPTY, 10}},
    {{255, 255, 255}, {TileType::EMPTY, 0}}
};

expected<pair<TileType, int>, unsigned> decode_tile(const Pixel &p){
    auto it = tile_map.find(p);
    if(it == tile_map.end()){
        cerr << (int) p.R << " " << (int) p.G << " " << (int) p.B << endl;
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

    for(unsigned r = 0;r < height; r++){
        for(unsigned c = 0;c < width; c++){
            auto tile = decode_tile(pixels.value()[r][c]);
            if(!tile.has_value()){
                return unexpected(tile.error());
            }
            ret.tiles[r][c] = tile.value().first;
            ret.scoring_zones[r][c] = tile.value().second;
        }
    }
    return ret;
}