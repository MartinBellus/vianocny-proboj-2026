#pragma once

#include <utility>
#include <vector>

#include "bot_positions.h"
#include "point.h"

class Zone{
    Point position;
    unsigned short radius;
    unsigned short id;
    unsigned score;
    std::map<PlayerID, int> get_player_counts(BotPositions&);

public:
    Zone(const Point& position, const unsigned short radius, const unsigned short id, const unsigned score)
        : position(position), radius(radius), id(id), score(score) {}

    Point get_position() const { return position; }
    unsigned short get_radius() const { return radius; }
    unsigned get_score() const { return score; }

    /// @brief Process score changes during a game tick
    /// @return vector of pairs <PlayerID, score change:int>
    std::vector<std::pair<PlayerID, int>> tick(BotPositions&);
};