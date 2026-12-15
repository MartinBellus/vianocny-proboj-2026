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
    for (Point pos : points_in_rectangle(new_left_top, new_right_bottom)) {
        if (map.blocks_movement(pos)) return std::unexpected(2);

        auto content = bot_positions.get_bot(pos);
        if (content.has_value() && content.value() != bot_id)
            return std::unexpected(3);
    }

    // Remove the bot from the old position if it has already been placed on the map
    if (is_placed) {
        const Point old_left_top = get_left_top();
        const Point old_right_bottom = get_right_bottom();
        bot_positions.clear_rect(old_left_top, old_right_bottom);
    }

    // Add the bot to the new position
    bot_positions.fill_rect(new_left_top, new_right_bottom, bot_id, owner_id);

    position = target_position;
    is_placed = true;
    return position;
}

void Bot::take_damage(Bullet *bullet) {
    if (!is_alive()) return;
    if (bullet->get_damage() < 0) {
        if (bullet->get_owner_id() == owner_id) {
            hp = hp - bullet->get_damage();
            hp = std::min(hp, max_hp);
        }
    } else if (bullet->get_owner_id() != owner_id) {
        hp = hp - bullet->get_damage();
        hp = std::min(hp, max_hp);
    }
}

std::set<BotID> Bot::get_visible_bots(const Map &map, const BotPositions &bot_positions) {
    // TODO constant
    constexpr unsigned SEE_THROUGH_BUSH_RANGE = 7;
    std::set<BotID> result;
    auto visible_positions = get_in_vision_range();

    for (auto i: visible_positions) {
        auto val = bot_positions.get_bot(i);

        // empty?
        if(!val.has_value()) continue;

        BotID iterated_bot_id = val.value();
        if(result.contains(iterated_bot_id)) continue;

        // TODO should it be euclidean?
        auto dist = (position - i).euclidean_dist();

        // bot is hidden in bush
        if(map.tile_at(i) == TileType::BUSH && dist > SEE_THROUGH_BUSH_RANGE) continue;

        auto raycast_end = ray_cast(position, i, [&map](const Point& p){return map.blocks_vision(p);});
        // field not visible
        if(raycast_end != i) continue;

        // ignore my bot
        if(iterated_bot_id == bot_id) continue;

        result.insert(iterated_bot_id);
    }

    return result;
}

std::vector<Bullet *> Bot::get_visible_bullets(const Map &map, const std::set<Bullet *>& bullets) {
    std::vector<Bullet *> result;

    for (auto i: bullets) {
        if (!i->is_alive()) continue;

        auto bullet_position = i->get_square();

        if((position-bullet_position).euclidean_dist() > vision_range) continue;

        auto rs = ray_cast(position, bullet_position, [&map](Point const pos){return map.blocks_vision(pos);});

        if(rs == bullet_position) {
            result.push_back(i);
        }
    }

    return result;
}

Bot::Bot(const std::string &name, const BotID bot_id,
         const PlayerID owner_id)
    : name(name),
      bot_id(bot_id),
      hp(0),
      owner_id(owner_id),
      position(0, 0),
      width(0),
      length(0),
      vision_range(0),
      shoot_cooldown_remaining(0),
      max_hp(0),
      is_placed(false) {
}

void Bot::die(BotPositions &bot_positions) {
    if (is_placed) {
        bot_positions.clear_rect(get_left_top(), get_right_bottom());
        is_placed = false;
    }
}

std::vector<Point> Bot::get_in_vision_range() const {
    // TODO can be optimized using some math
    std::vector<Point> res;
    const Point vision_vec(vision_range, vision_range);
    const Point left_top = position - vision_vec;
    const Point right_bottom = position + vision_vec;
    for(Point pos : points_in_rectangle(left_top, right_bottom)) {
        if((position-pos).dist2() <= vision_range*vision_range) {
            res.push_back(pos);
        }
    }
    return res;
}



