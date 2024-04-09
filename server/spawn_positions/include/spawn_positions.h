#pragma once

#include "point.h"
#include <vector>
#include <map>

#include "helper_classes.h"

class SpawnPositions {
private:
    std::map<BotID, Point> data;
public:
    SpawnPositions(){};
    unsigned init(const std::vector<Point> positions, std::vector<std::vector<BotID>> bot_ids);
    Point get_position(const BotID bot_id) const;
};
