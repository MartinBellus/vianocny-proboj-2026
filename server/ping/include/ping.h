#pragma once

#include "point.h"
#include "helper_classes.h"

class Ping{
    Point position;
    unsigned value;
    PlayerID player;
    BotID bot;
    
public:

    Ping(const Point& position, const unsigned value, const PlayerID player, const BotID bot)
        : position(position), value(value), player(player), bot(bot) {}

    Point get_position() const { return position; }
    unsigned get_value() const { return value; }
    PlayerID get_player() const { return player; }
    BotID get_bot() const { return bot; }
};