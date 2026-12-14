#include <cstdio>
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

    string marshall_tile(const TileType& tile){
        stringstream ss;
        int tile_repr = static_cast<int>(tile);
        ss << "{\"type\":" << tile_repr << "}";
        return ss.str();
    }

    string marshall_vec2d(const Vec2D& vec){
        stringstream ss;
        ss << "[" << vec.x << "," << vec.y << "]";
        return ss.str();
    }

    string marshall_bullet(const Bullet* bullet){
        stringstream ss;
        ss << "{\"position\":" << marshall_vec2d(bullet->get_position())
        << ",\"direction\":" << marshall_vec2d(bullet->get_direction())
        << ",\"owner\":" << bullet->get_owner_id()
        << ",\"id\":" << bullet->get_id()
        << ",\"bot_id\":" << bullet->get_bot_id()
        << "}";
        return ss.str();
    }

    string marshall_bot(const Bot* bot){
        stringstream ss;
        ss << "{\"name\":\"" << bot->get_bot_name() << "\""
        << ",\"class\":\"" << bot->get_class() << "\""
        << ",\"position\":" << marshall_point(bot->get_position())
        << ",\"health\":" << bot->get_health()
        << ",\"width\":" << bot->get_width()
        << ",\"length\":" << bot->get_length()
        << ",\"vision_range\":" << bot->get_vision_range()
        << ",\"player\":" << bot->get_owner()
        << ",\"bot_id\":" << bot->get_bot_id()
        << ",\"shoot_cooldown\":" << bot->get_shoot_cooldown_remaining() << "}";
        return ss.str();
    }

    string marshall_ping(const Ping& ping){
        stringstream ss;
        ss << "{\"position\":" << marshall_point(ping.get_position()) << ","
        << "\"value\":" << ping.get_value() << ","
        << "\"bot\":" << ping.get_bot() << ","
        << "\"player\":" << ping.get_player() << "}";
        return ss.str();
    }

    string marshall_zone(const Zone& zone){
        stringstream ss;
        ss << "{\"position\":" << marshall_point(zone.get_position()) << ","
        << "\"radius\":" << zone.get_radius() << "}";
        return ss.str();
    }

#ifdef ENABLE_DEBUG_DRAW
    string marshall_debug_draw(const DebugDraw& item){
        char hex_color[8];
        std::snprintf(hex_color, sizeof(hex_color), "#%06x", item.color & 0xFFFFFFu);
        stringstream ss;
        if(item.type == DebugDraw::Type::Dot){
            ss << "{\"type\":\"dot\""
            << ",\"pos\":[" << item.x1 << "," << item.y1 << "]"
            << ",\"color\":\"" << hex_color << "\""
            << ",\"bot\":" << item.bot
            << ",\"player\":" << item.player << "}";
        } else {
            ss << "{\"type\":\"line\""
            << ",\"start\":[" << item.x1 << "," << item.y1 << "]"
            << ",\"end\":[" << item.x2 << "," << item.y2 << "]"
            << ",\"color\":\"" << hex_color << "\""
            << ",\"bot\":" << item.bot
            << ",\"player\":" << item.player << "}";
        }
        return ss.str();
    }
#endif
};

string observer::marshall_map(const Map& map){
    stringstream ss;
    ss << "{\"width\":" << map.get_width() << ",\"height\":" << map.get_height() << ",\"tiles\":[";
    for(unsigned i = 0; i < map.get_height(); i++){
        ss << "[";
        for(unsigned j = 0; j < map.get_width(); j++){
            auto tile = map.tile_at(Point(j, i));
            if(tile.has_value())
                ss << marshall_tile(tile.value());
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
        ss << marshall_ping(pings[i]);
        if(i != pings.size()-1)
            ss << ",";
    }
    ss << "]";
    return ss.str();
};

string observer::marshall_zones(const vector<Zone>& zones){
    stringstream ss;
    ss << "[";
    for(unsigned i = 0;i < zones.size();i++){
        ss << marshall_zone(zones[i]);
        if(i != zones.size() - 1)
            ss << ",";
    }
    ss << "]";
    return ss.str();
}

string observer::marshall_scores(const map<string, int>& scores){
    stringstream ss;
    ss << "[";
    for(auto it = scores.begin(); it != scores.end(); it++){
        ss << "{";
        ss << "\"name\":\"" << it->first << "\",";
        ss << "\"score\":" << "{";
        ss << "\"final_score\":" << it->second;
        ss << "}";
        ss << "}";
        if(it != --scores.end())
            ss << ",";
    }
    ss << "]";
    return ss.str();
}

#ifdef ENABLE_DEBUG_DRAW
string observer::marshall_debug_draws(const vector<DebugDraw>& debug_draws){
    stringstream ss;
    ss << "[";
    for(unsigned i = 0; i < debug_draws.size(); i++){
        ss << marshall_debug_draw(debug_draws[i]);
        if(i != debug_draws.size() - 1)
            ss << ",";
    }
    ss << "]";
    return ss.str();
}
#endif