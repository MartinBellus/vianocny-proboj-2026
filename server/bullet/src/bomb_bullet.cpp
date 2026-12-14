#include "bomb_bullet.h"

std::vector<BotID> BombBullet::tick(Map& map, BotPositions& bot_positions){
    std::set<BotID> hit_bots;

    auto target_vec = get_target().to_vec2d();
    bool is_behind_target = (target_vec - position) * (target_vec - (position + direction)) <= 0;

    position += direction;
    remaining_turns--;

    if(is_behind_target){
        position = target.to_vec2d();
        alive = false;
    }

    if(remaining_turns <= 0) alive = false;

    if(!alive){
        constexpr int BOMB_EXPLOSION_DMG = 10;
        damage = BOMB_EXPLOSION_DMG;

        const Point EXPLOSION_OFFSET = Point(2,2);

        auto pos_square = get_square();
        auto upper_left = pos_square - EXPLOSION_OFFSET;
        auto lower_right = pos_square + EXPLOSION_OFFSET;

        for(auto pos : points_in_rectangle(upper_left, lower_right)){
            auto val = bot_positions.get_bot(pos);
            if(!val.has_value()) continue;
            hit_bots.insert(val.value());
        }
    }

    return std::vector<BotID>(hit_bots.begin(), hit_bots.end());
}