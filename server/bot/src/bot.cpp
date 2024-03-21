#include "bot.h"
#include "point.h"
#include "marching.h"

std::vector<Point> Bot::get_visible(const Map& map) const {
    return fov(position, vision_range,
               [&](Point p) { return !map.is_transparent(p); });
}

std::expected<const Point, unsigned> Bot::move(const Point& target_position,
                                               const Map& map) {
    if ((target_position - position).manhattan_dist() > 1) return std::unexpected(1);

    const Point left_top = position - Point(width / 2, length / 2);
    const Point right_bottom =
        position + Point((width - 1) / 2, (length - 1) / 2);

    for (unsigned x = left_top.x; x <= right_bottom.x; x++) {
        for (unsigned y = left_top.y; y <= right_bottom.y; y++) {
            if (map.is_solid(Point(x, y))) return std::unexpected(2);
        }
    }

    position = target_position;
    return position;
}

void Bot::take_damage(const Bullet& bullet) {
    // TODO consider friendly fire
    if (bullet.get_owner_id() != owner_id){
        hp = std::min((unsigned) 0, hp - bullet.get_damage()); 
    }
}

// TODO not implemented
std::expected<const Bullet, unsigned> Bot::shoot(const Point& target_position) {
    return std::unexpected(42);
}