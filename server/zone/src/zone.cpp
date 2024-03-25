#include "zone.h"

std::vector<std::pair<BotID, int>> Zone::tick(BotPositions& bot_positions){
    std::vector<std::pair<BotID, int>> score_changes;
    
    // iterate over all positions within the radius
    
    // TODO decide behaviour, currently just adds 1 point to all bots in the zone

    auto [x,y] = position;
    
    for(int i = x - radius; i <= x + radius; i++){
        for(int j = y - radius; j <= y + radius; j++){
            Point p = {i, j};
            if((p - position).euclidean_dist() > radius){
                continue;
            }
            
            auto bot = bot_positions.get_bot(p);
            if(bot.has_value()){
                score_changes.push_back({bot.value(), 1});
            }
        }
    }
    return score_changes;
}