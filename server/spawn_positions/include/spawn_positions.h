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

    /// @brief initialize and map bot_ids to positions clustered by team
    /// @param positions 
    /// @param bot_ids 
    /// @return 0 if successful, error code otherwise 
    unsigned init(const std::vector<Point> positions, std::vector<std::vector<BotID>> bot_ids);
    
    /// @brief get spawn position of bot
    Point get_position(const BotID bot_id) const;
    const std::map<BotID, Point> dump_data(){return data;}
};
