#include "bullet.h"

#include "marching.h"

Bullet::Bullet(const Point& source, const Point& target, float damage,
               PlayerID owner_id, BotID bot_id, float speed)
    : source(source),
      position(source),
      target(target),
      damage(damage),
      owner_id(owner_id),
      bot_id(bot_id),
      speed(speed) {

    direction = Vec2D(target.x - source.x, target.y - source.y).normalize()*speed;
    ignored_bots.insert(bot_id); // don't hit the bot that fired the bullet
    // TODO set range
}

std::vector<BotID> Bullet::tick(Map& map, BotPositions& bot_positions) {
    std::vector<BotID> hit_bots;

    auto blocking_lambda = [&](Point p) { return map.blocks_bullets(p); };
    std::vector<Point> hit_squares =
        ray_marching(source, position, target, blocking_lambda, speed);

    for (Point p : hit_squares) {
        if (!bot_positions.contains_bot(p)) continue;

        BotID bot_id = bot_positions.get_bot(p).value();

        if (ignored_bots.count(bot_id) != 0) continue;

        ignored_bots.insert(bot_id);
        
        hit_bots.push_back(bot_id);
    }

    remaining_range = std::max(0.0f, remaining_range - speed);
    position = hit_squares.back();
    
    return hit_bots;
}

Point Bullet::get_direction() const {
    Point dir = target - source;
    int _gcd = gcd(abs(dir.x), abs(dir.y));
    return dir/_gcd;
}

Vec2D Bullet::get_real_position() const {
    Vec2D cur_pos = Vec2D(position.x, position.y);
    return direction*(cur_pos*direction)/(direction*direction);
}

Bullet::~Bullet() {}