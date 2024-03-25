#pragma once

#include <utility>
#include <vector>

#include "bot_positions.h"
#include "point.h"

class Zone{
    Point position;
    unsigned short radius;
    unsigned short id;

public:
    Zone(const Point& position, const unsigned short radius, const unsigned short id)
        : position(position), radius(radius), id(id) {}

    Point get_position() const { return position; }
    unsigned short get_radius() const { return radius; }

    /// @brief Process score changes during a game tick
    /// @return vector of pairs <BotID, score change:int>
    std::vector<std::pair<BotID, int>> tick(BotPositions&);
};