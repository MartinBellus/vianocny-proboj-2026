#include <sstream>
#include "marshall.h"
#include "bot_positions.h"

using namespace std;

namespace observer{
    string marshall_point(const Point& point){
        stringstream ss;
        ss << "[" << point.x << "," << point.y << "]";
        return ss.str();
    }

    // TODO mozno chcem posielat int
    string marshall_tile(const TileType& tile, int score){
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

    string marshall_vec2d(const Vec2D& vec){
        stringstream ss;
        ss << "[" << vec.x << "," << vec.y << "]";
        return ss.str();
    }

    // TODO co vsetko treba posielat?
    string marshall_bullet(const Bullet* bullet){
        stringstream ss;
        ss << "{\"position\":" << marshall_vec2d(bullet->get_position())
        << ",\"direction\":" << marshall_vec2d(bullet->get_direction())
        << ",\"owner\":\"" << bullet->get_owner_id() << "\"}";
        return ss.str();
    }

    string marshall_bot(const Bot* bot){
        stringstream ss;
        ss << "{\"name\":\"" << bot->get_bot_name() << "\""
        << ",\"class\":\"" << bot->get_class() << "\""  // TODO mozno class_id
        << ",\"position\":" << marshall_point(bot->get_position())
        << ",\"health\":" << bot->get_health()
        << ",\"width\":" << bot->get_width()
        << ",\"length\":" << bot->get_length()
        << ",\"vision_range\":" << bot->get_vision_range()
        << ",\"shoot_cooldown\":" << bot->get_shoot_cooldown_remaining() << "}";
        return ss.str();
    }
};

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

string observer::marshall_bots(const vector<Bot*> &bots){
    stringstream ss;
    ss << "[";
    for(unsigned i = 0; i < bots.size(); i++){
        ss << marshall_bot(bots[i]);
        if(i != bots.size()-1)
            ss << ",";
    }
    ss << "]";
    return ss.str();
}

string observer::marshall_bullets(const set<Bullet*> bullets){
    stringstream ss;
    ss << "[";
    for(auto bullet : bullets){
        ss << marshall_bullet(bullet);
        if(bullet != *bullets.rbegin())
            ss << ",";
    }
    ss << "]";
    return ss.str();
}

string observer::marshall_pings(const vector<Ping>& pings){
    stringstream ss;
    ss << "[";
    for(unsigned i = 0; i < pings.size(); i++){
        ss << "{\"position\":" << marshall_point(pings[i].get_position()) << ","
        << "\"value\":" << pings[i].get_value() << ","
        << "\"bot\":" << pings[i].get_bot() << ","
        << "\"player\":" << pings[i].get_player() << "}";
        if(i != pings.size()-1)
            ss << ",";
    }
    ss << "]";
    return ss.str();
};