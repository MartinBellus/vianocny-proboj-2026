#include "zone.h"
#include <set>

std::map<PlayerID, int> Zone::get_player_counts(BotPositions& bot_positions) {
    std::map<PlayerID, int> contained_player_counts;

    // iterate over all positions within the radius

    Point offset_vec(radius, radius);
    Point left_bottom = position - offset_vec;
    Point right_top = position + offset_vec;

    std::set<BotID> seen_bots;

    for(Point p : points_in_rectangle(left_bottom, right_top)){
        if((p - position).dist2() > (long long)radius * radius){
            continue;
        }

        auto bot = bot_positions.get_bot(p);
        if(bot.has_value()){
            if(!seen_bots.contains(bot.value())){
                auto owner = bot_positions.get_owner(p).value();
                contained_player_counts[owner]++;
                seen_bots.insert(bot.value());
            }
        }
    }

    return contained_player_counts;
}

std::vector<std::pair<PlayerID, int>> Zone::tick(BotPositions& bot_positions){
    std::vector<std::pair<PlayerID, int>> score_changes;

    int max_count = 0;
    std::optional<PlayerID> max_count_player_id = std::nullopt;

    auto player_counts = get_player_counts(bot_positions);

    for(auto& [id, cnt] : player_counts) {
        if(cnt > max_count) {
            max_count = cnt;
            max_count_player_id = id;
        }
        else if(cnt == max_count) {
            // if there is an equal number of top players, none receives points
            max_count_player_id = std::nullopt;
        }
    }

    if(max_count_player_id.has_value()) {
        score_changes.emplace_back(max_count_player_id.value(), score);
    }

    return score_changes;
}
