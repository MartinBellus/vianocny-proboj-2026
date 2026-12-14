#include "bullet.h"
#include "marching.h"

unsigned Bullet::id_counter = 0;

Bullet::Bullet(const Point& source, const Point& target, float damage,
               PlayerID owner_id, BotID bot_id, float speed, unsigned lifetime)
    : source(source),
      target(target),
      damage(damage),
      owner_id(owner_id),
      bot_id(bot_id),
      speed(speed),
      bullet_id((BulletID) id_counter++),
      alive(true),
        remaining_turns(lifetime)


{

    position = Vec2D(source.x, source.y);
    Vec2D diff(static_cast<float>((long long)target.x - source.x),
               static_cast<float>((long long)target.y - source.y));
    float len = diff.length();
    direction = (len > 0.0f) ? (diff / len) * speed : Vec2D(0.0f, 0.0f);
    ignored_bots.insert(bot_id); // don't hit the bot that fired the bullet
}

std::vector<BotID> Bullet::tick(Map& map, BotPositions& bot_positions) {
    std::vector<BotID> hit_bots;

    auto blocking_lambda = [&](Point p) { return map.blocks_bullets(p); };
    std::vector<Point> hit_squares = get_hit_squares(blocking_lambda);
    bool hit = false;
        
    for (Point p : hit_squares) {
        if(map.blocks_bullets(p)) {
            alive = false;
            hit = true;
            position = project(p);
            break;
        }

        if (!bot_positions.contains_bot(p)) continue;

        BotID bot_id = bot_positions.get_bot(p).value();

        if (ignored_bots.count(bot_id) != 0) continue;

        ignored_bots.insert(bot_id);
        
        hit_bots.push_back(bot_id);
    }

    remaining_turns--;

    if(remaining_turns <= 0) alive = false;

    if(!hit)
        position += direction;
    
    return hit_bots;
}

std::vector<Point> Bullet::get_hit_squares(std::function<bool(const Point&)> isBlocked){
    Point current = get_square();
    Vec2D bullet_finish_pos = position + direction;
    Point bullet_finish_pos_rounded = Point((int)round(bullet_finish_pos.x), (int)round(bullet_finish_pos.y));
    return ray_marching(current, bullet_finish_pos_rounded, target, get_reduced_direction(), isBlocked);
}

Point Bullet::get_reduced_direction() const{
    Point dir = target - source;
    int _gcd = std::gcd(dir.x, dir.y);
    if(_gcd == 0)
        return Point(0,0);
    return dir/_gcd;
}

Vec2D Bullet::project(Point p) const{
    const float epsilon = 1e-4;
    float l = 0, r = 1;
    Point discreete_direction = target - source;
    while(r - l > epsilon){
        float m = (l + r) / 2;
        Vec2D mid_pos = position + direction * m;
        Point pos = Point((int)round(mid_pos.x), (int)round(mid_pos.y));
        if(dot(pos - p, discreete_direction) > 0)
            r = m;
        else
            l = m;
    }
    return position + direction * l;
}

Bullet::~Bullet() {}