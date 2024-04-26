#include "bot.h"

#include "marching.h"
#include "point.h"

std::vector<Point> Bot::get_visible(const Map &map) const {
    return fov(position, vision_range,
               [&](Point p) { return map.blocks_vision(p); });
}

std::expected<const Point, unsigned> Bot::move(const Point target_position,
                                               const Map &map,
                                               BotPositions &bot_positions) {
    if ((target_position - position).manhattan_dist() > 1)
        return std::unexpected(1);

    return change_position(target_position, map, bot_positions);
}

std::expected<const Point, unsigned> Bot::change_position(const Point target_position, const Map &map,
                                                          BotPositions &bot_positions) {
    const Point new_left_top = get_left_top(target_position);
    const Point new_right_bottom = get_right_bottom(target_position);

    // Check if the new position is blocked by walls or other bots
    for (int x = new_left_top.x; x <= new_right_bottom.x; x++) {
        for (int y = new_left_top.y; y <= new_right_bottom.y; y++) {
            if (map.blocks_movement(Point(x, y))) return std::unexpected(2);

            auto content = bot_positions.get_bot(Point(x, y));
            if (content.has_value() && content.value() != bot_id)
                return std::unexpected(3);
        }
    }

    const Point old_left_top = get_left_top();
    const Point old_right_bottom = get_right_bottom();

    // Remove the bot from the old position
    
    bot_positions.clear_rect(old_left_top, old_right_bottom);

    // Add the bot to the new position
    
    bot_positions.fill_rect(new_left_top, new_right_bottom, bot_id, owner_id);

    position = target_position;
    return position;
}

void Bot::take_damage(Bullet *bullet) {
    // TODO consider friendly fire
    if (bullet->get_owner_id() != owner_id) {
        hp = hp - bullet->get_damage();
    }
}

std::set<BotID> Bot::get_visible_bots(const Map &map, const BotPositions &bot_positions) {
    // TODO constant
    constexpr unsigned SEE_EVERYTHING_RANGE = 5;
    std::set<BotID> result;
    auto visible_positions = get_in_vision_range();

    for (auto i: visible_positions) {
        auto val = bot_positions.get_bot(i);

        if (val.has_value()){
            BotID bot_id = val.value();
            if(result.contains(bot_id)) continue;
            // TODO should it be euclidean?
            auto dist = (position - i).euclidean_dist();

            if(dist <= SEE_EVERYTHING_RANGE) {
                result.insert(bot_id);
                continue;
            }
            auto raycast_end = ray_cast(position, i, [&map](const Point& p){return map.blocks_vision(p);});
            if(raycast_end == i) {
                result.insert(bot_id);
            }

        }
    }

    return result;
}

std::vector<Bullet *> Bot::get_visible_bullets(const Map &map, const std::set<Bullet *>& bullets) {
    std::vector<Bullet *> result;

    for (auto i: bullets) {
        auto bullet_position = i->get_square();

        if((position-bullet_position).euclidean_dist() > vision_range) continue;

        auto rs = ray_cast(position, bullet_position, [&map](Point const pos){return map.blocks_bullets(pos);});

        if(rs == bullet_position) {
            result.push_back(i);
        }
    }

    return result;
}

Bot::Bot(const std::string &name, const BotID bot_id,
         const PlayerID owner_id)
    : name(name), bot_id(bot_id), owner_id(owner_id){
}

void Bot::die(BotPositions &bot_positions) {
    bot_positions.clear_rect(get_left_top(), get_right_bottom());
}

std::vector<Point> Bot::get_in_vision_range() const {
    // TODO can be optimized using some math
    std::vector<Point> res;
    for(int dx = -vision_range; dx<= vision_range; dx++) {
        for(int dy = -vision_range; dy <= vision_range; dy++) {
            Point delta(dx, dy);
            Point p = position + delta;
            if((position-p).euclidean_dist() <= vision_range) {
                res.push_back(p);
            }
        }
    }
    return res;
}



