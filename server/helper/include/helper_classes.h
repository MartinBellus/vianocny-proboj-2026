#pragma once

#include <cstdint>
#include <sstream>
#include <optional>
#include <iostream>
#include <string>
#include <vector>

//using PlayerID = unsigned short;
enum class PlayerID : unsigned short {};
inline std::ostream& operator<<(std::ostream& os, const PlayerID& id){
    return os << static_cast<unsigned short>(id);
}

//using BotID = unsigned;
enum class BotID : unsigned {};
inline std::ostream& operator<<(std::ostream& os, const BotID& id){
    return os << static_cast<unsigned>(id);
}

enum class BulletID : unsigned {};
inline std::ostream& operator<<(std::ostream& os, const BulletID& id){
    return os << static_cast<unsigned>(id);
}

using data_stream = std::stringstream;

struct DeadBot{
    BotID bot_id;
    PlayerID owner_id;
    std::string bot_name;
    std::string owner_name;
    unsigned short respawn_time;
    
    DeadBot(BotID bot_id, PlayerID owner_id, std::string bot_name, std::string owner_name, unsigned short respawn_time)
        : bot_id(bot_id), owner_id(owner_id), bot_name(bot_name), owner_name(owner_name), respawn_time(respawn_time) {}
    
    bool operator<(const DeadBot& other) const{
        return respawn_time > other.respawn_time;
    }
};

struct BotName{
    std::string name;
    std::string team;
    BotID id;
    
    BotName(std::string name, std::string team, BotID id)
        : name(name), team(team), id(id) {}
};

struct Turn{
    struct MoveTurn{
        int x;
        int y;
        
        MoveTurn(int x, int y)
            : x(x), y(y) {}
    };
    struct ShootTurn{
        int x;
        int y;
        
        ShootTurn(int x, int y)
            : x(x), y(y) {}
    };
    struct PingPosition{
        int x;
        int y;
        unsigned value;
        
        PingPosition(int x, int y, unsigned  value)
            : x(x), y(y), value(value){}
    };
    Turn() : move(std::nullopt), shoot(std::nullopt), ping(std::nullopt) {};
    std::optional<MoveTurn> move;
    std::optional<ShootTurn> shoot;
    std::optional<PingPosition> ping;
#ifdef ENABLE_DEBUG_DRAW
    struct DebugDotTurn{
        float x;
        float y;
        uint32_t color;
    };
    struct DebugLineTurn{
        float x1;
        float y1;
        float x2;
        float y2;
        uint32_t color;
    };
    std::vector<DebugDotTurn> debug_dots;
    std::vector<DebugLineTurn> debug_lines;
#endif
};

#ifdef ENABLE_DEBUG_DRAW
struct DebugDraw{
    enum class Type{
        Dot,
        Line
    };
    Type type;
    float x1;
    float y1;
    float x2;
    float y2;
    uint32_t color;
    BotID bot;
    PlayerID player;
};
#endif