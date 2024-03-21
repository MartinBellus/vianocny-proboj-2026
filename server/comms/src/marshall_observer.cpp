#include <sstream>
#include "marshall.h"

using namespace std;

string observer::marshall_map(const Map& map){
    stringstream ss;
    ss << "{\"width\":" << map.get_width() << ",\"height\":" << map.get_height() << ",\"tiles\":[";
    for(unsigned i = 0; i < map.get_height(); i++){
        ss << "[";
        for(unsigned j = 0; j < map.get_width(); j++){
            auto tile = map.tile_at(Point(j, i));
            auto score = map.score_at(Point(j, i));
            if(tile.has_value() && score.has_value())
                ss << marshall_tile(tile.value(), score.value());
            else
                ss << "null";
            if(j != map.get_width()-1)
                ss << ",";
        }
        ss << "]";
        if(i != map.get_height()-1)
            ss << ",";
    }
    ss << "]}";
    return ss.str();
}

string observer::marshall_tile(const TileType& tile, int score){
    stringstream ss;
    string tile_repr;
    switch (tile){
        case TileType::WALL:
            tile_repr = "wall";
            break;
        case TileType::WATER:
            tile_repr = "water";
            break;
        case TileType::BUSH:
            tile_repr = "bush";
            break;
        case TileType::EMPTY:
            tile_repr = "empty";
            break;
        default:
            tile_repr = "unknown";
    }
    ss << "{\"type\":\"" << tile_repr << "\",\"score\":" << score << "}";
    return ss.str();
}