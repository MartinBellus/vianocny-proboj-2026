#pragma once

#include "point.h"
#include "helper_classes.h"

class Ping{
    Point position;
    unsigned value;
    PlayerID player;
    BotID bot;
    unsigned team_bot_id;
    
public:

    Ping(const Point& position, const unsigned value, const PlayerID player, const BotID bot, const unsigned team_bot_id)
        : position(position), value(value), player(player), bot(bot), team_bot_id(team_bot_id) {}

    Point get_position() const { return position; }
    unsigned get_value() const { return value; }
    PlayerID get_player() const { return player; }
    BotID get_bot() const { return bot; }
    unsigned get_team_bot_id() const { return team_bot_id; }
};