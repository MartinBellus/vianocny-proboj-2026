#include "marshall.h"
#include "helper_classes.h"

using namespace std;

namespace client{
    string marshall_tile(const TileType& tile){
        return to_string(static_cast<unsigned>(tile));
    }

    /// @brief Marshall bot
    /// @param bot 
    /// @return String representation of bot. Format `x y class_id team_id`
    string marshall_bot(const Bot* bot){
        data_stream ret;

        // Position
        ret << bot->get_position().x << " " << bot->get_position().y << " ";

        // Class
        ret << bot->get_class_id() << " ";

        // Team
        ret << bot->get_owner_id();

        return ret.str();
    }

    string marshall_bullet(const Bullet* bullet){
        data_stream ret;

        // TODO co vsetko chcu vidiet hraci?
        ret << bullet->get_position().x << " " << bullet->get_position().y << " "
            << bullet->get_reduced_direction().x << " " << bullet->get_reduced_direction().y << " "
            << bullet->get_target().x << " " << bullet->get_target().y << " "
            << bullet->get_speed() << " "
            << bullet->get_lifetime() << " "
            << bullet->get_damage() << " "
            << bullet->get_type() << " "
            << bullet->get_owner_id();

        return ret.str();
    }

    string marshall_zone(Zone zone){
        data_stream ret;

        ret << zone.get_position().x << " " << zone.get_position().y << " "
        << zone.get_radius() << " "
        // TODO add zone score
        // << zone.get_score(); 
        << 10;
        // TODO add owner

        return ret.str();
    }

    string marshall_ping(Ping ping){
        data_stream ret;

        Point pos = ping.get_position();

        ret << pos.x << " " << pos.y << " " << ping.get_value() << " " << ping.get_bot();
        return ret.str();
    }
};

string client::marshall_my_bot(const Bot* bot){
    data_stream ret;

    // Construct header
    ret << "MY_BOT 3\n";

    // Bot info
    ret << marshall_bot(bot) << "\n";

    // Additional stats
    // TODO zatial len HP a cooldown
    ret << bot->get_health() << "\n"
        << bot->get_shoot_cooldown_remaining() << "\n";

    return ret.str();
}

string client::marshall_map(const Map& map){
    data_stream ret;
    unsigned width = map.get_width(), height = map.get_height();

    // Construct header
    ret << "MAP " << height + 1 << "\n";

    // Size of map
    ret << width << " " << height << "\n";

    // Map
    for(unsigned i = 0; i < height; i++){
        for(unsigned j = 0; j < width; j++){
            auto tile = map.tile_at(Point(j, i));
            if(tile.has_value())
                ret << marshall_tile(tile.value());
            else
                ret << "0";
            if(j != width-1)
                ret << " ";
        }
        ret << "\n";
    }

    return ret.str();
}

string client::marshall_visible_bots(const vector<Bot*>& bots){
    data_stream ret;

    // Construct header
    ret << "VISIBLE_BOTS " << bots.size() << "\n";

    // Bots
    for(unsigned i = 0; i < bots.size(); i++){
        ret << marshall_bot(bots[i]) << "\n";
    }

    return ret.str();
}

string client::marshall_visible_bullets(const vector<Bullet*>& bullets){
    data_stream ret;

    // Construct header
    ret << "VISIBLE_BULLETS " << bullets.size() << "\n"; 

    // Bullets
    for(unsigned i = 0; i < bullets.size(); i++){
        ret << marshall_bullet(bullets[i]) << "\n";
    }

    return ret.str();
}

string client::marshall_visible_points(const vector<Point>& points){
    data_stream ret;

    // Construct header
    ret << "VISIBLE_POINTS " << points.size() << "\n";
    for(auto point : points){
        ret << point.x << " " << point.y << "\n";
    }
    return ret.str();
}

string client::marshall_pings(const vector<Ping>& pings){
    data_stream ret;

    // Construct header
    ret << "PINGS " << pings.size() << "\n";

    // Pings
    for(unsigned i = 0; i < pings.size(); i++){
        ret << marshall_ping(pings[i]) << "\n";
    }

    return ret.str();
}

string client::marshall_zones(const vector<Zone>& zones){
    data_stream ret;

    // Construct header
    ret << "ZONES " << zones.size() << "\n";

    // Zones
    for(unsigned i = 0;i < zones.size(); i++)
        ret << marshall_zone(zones[i]) << "\n";
    
    return ret.str();
}

string client::marshall_spawn_info(const vector<pair<Point, int>>& spawn_info, int bot_id, int team_id){
    data_stream ret;

    // Construct header
    ret << "SPAWN_INFO " << spawn_info.size() + 1 << "\n";

    // My bot_id and team_id
    ret << bot_id << " " << team_id << "\n";

    // Spawn info
    for(unsigned i = 0; i < spawn_info.size(); i++){
        // TODO mozno aj bot_id
        ret << spawn_info[i].first.x << " " << spawn_info[i].first.y << " " << spawn_info[i].second << "\n";
    }

    return ret.str();
}