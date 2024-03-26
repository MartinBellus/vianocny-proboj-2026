#include "bot.h"

#include "marching.h"
#include "point.h"

std::vector<Point> Bot::get_visible(const Map& map) const {
    return fov(position, vision_range,
               [&](Point p) { return map.blocks_vision(p); });
}

std::expected<const Point, unsigned> Bot::move(const Point target_position,
                                               const Map& map,
                                               BotPositions& bot_positions) {
    if ((target_position - position).manhattan_dist() > 1)
        return std::unexpected(1);

    const Point new_left_top = target_position - Point(width / 2, length / 2);
    const Point new_right_bottom =
        position + Point((width - 1) / 2, (length - 1) / 2);

    // Check if the new position is blocked by walls or other bots
    for (int x = new_left_top.x; x <= new_right_bottom.x; x++) {
        for (int y = new_left_top.y; y <= new_right_bottom.y; y++) {
            if (map.blocks_movement(Point(x, y))) return std::unexpected(2);
            if (bot_positions.contains_bot(Point(x, y)))
                return std::unexpected(3);
        }
    }

    const Point old_left_top = position - Point(width / 2, length / 2);
    const Point old_right_bottom =
        position + Point((width - 1) / 2, (length - 1) / 2);

    // Remove the bot from the old position
    for (int x = old_left_top.x; x <= old_right_bottom.x; x++) {
        for (int y = old_left_top.y; y <= old_right_bottom.y; y++) {
            bot_positions.remove(Point(x, y));
        }
    }

    // Add the bot to the new position
    for (int x = new_left_top.x; x <= new_right_bottom.x; x++) {
        for (int y = new_left_top.y; y <= new_right_bottom.y; y++) {
            bot_positions.add(Point(x, y), bot_id);
        }
    }

    position = target_position;
    return position;
}

void Bot::take_damage(Bullet* bullet) {
    // TODO consider friendly fire
    if (bullet->get_owner_id() != owner_id) {
        hp = std::min(0.f, hp - bullet->get_damage());
    }
}