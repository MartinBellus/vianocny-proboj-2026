#pragma once
#include <sstream>

using PlayerID = unsigned short;
using BotID = unsigned;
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