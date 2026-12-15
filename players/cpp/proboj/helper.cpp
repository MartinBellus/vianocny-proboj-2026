#include "helper.h"
#include <algorithm>
#include <cstdlib>
#include <limits>
#include <numeric>
#include <utility>

namespace {
std::vector<Point> march(const Point& current, const Point& last,
                         const Point& offset, long long dx, long long dy,
                         const std::function<bool(const Point&)>& isBlocked) {
    if ((dx == 0 && dy == 0) || isBlocked(current)) {
        return {current};
    }

    std::vector<Point> dir;
    if (dx != 0) dir.push_back({dx > 0 ? 1 : -1, 0});
    if (dy != 0) dir.push_back({0, dy > 0 ? 1 : -1});

    long long abs_dx = std::llabs(dx);
    long long abs_dy = std::llabs(dy);

    long long period = abs_dx + abs_dy;
    long long skip_mod = std::numeric_limits<long long>::max();
    if (abs_dx % 2 != 0 && abs_dy % 2 != 0) {
        skip_mod = period / 2;
    }

    long long cx = (long long)current.x - offset.x;
    long long cy = (long long)current.y - offset.y;
    long long tx = (long long)last.x - offset.x;
    long long ty = (long long)last.y - offset.y;

    long long step = (std::llabs(cx) + std::llabs(cy)) % period;
    if (cx * dx + cy * dy < 0) {
        step = (period - step) % period;
    }

    long long max_steps = std::llabs((long long)last.x - current.x) +
                          std::llabs((long long)last.y - current.y);
    long long steps_taken = 0;

    std::vector<Point> ret{current};
    while ((cx != tx || cy != ty) && steps_taken < max_steps) {
        step++;
        steps_taken++;
        long long mn = std::numeric_limits<long long>::max();
        long long nx = cx + dir[0].x;
        long long ny = cy + dir[0].y;
        for (Point d : dir) {
            long long cand_x = cx + d.x;
            long long cand_y = cy + d.y;
            long long dt = std::llabs(dy * cand_x - dx * cand_y);
            if (dt < mn) {
                mn = dt;
                nx = cand_x;
                ny = cand_y;
            }
        }

        cx = nx;
        cy = ny;

        if (step % period != skip_mod) {
            Point pt(static_cast<int>(cx + offset.x),
                     static_cast<int>(cy + offset.y));
            ret.push_back(pt);
            if (isBlocked(pt)) break;
        }
    }
    return ret;
}

std::pair<long long, long long> reduced_dir(const Point& start,
                                            const Point& end) {
    long long dx = (long long)end.x - start.x;
    long long dy = (long long)end.y - start.y;
    long long g = std::gcd(std::llabs(dx), std::llabs(dy));
    if (g == 0) return {0, 0};
    return {dx / g, dy / g};
}
}  // namespace

bool ray_cast(const Point& start, const Point& end, const Map& map,
              std::function<bool(const Point&, const Map&)> isBlocking) {
    auto [dx, dy] = reduced_dir(start, end);
    auto squares =
        march(start, end, start, dx, dy,
              [&](const Point& p) { return isBlocking(p, map); });
    return !squares.empty() && squares.back() == end;
}

std::vector<Point> get_squares(const Point& start, const Point& end) {
    auto [dx, dy] = reduced_dir(start, end);
    return march(start, end, start, dx, dy, [](const Point&) { return false; });
}

std::optional<BombExplosion> predict_bomb(const Bullet& bullet, const Map& map) {
    if (bullet.bullet_class != BulletClass::BombBullet || bullet.ttl <= 0) return std::nullopt;

    Vec2D pos = bullet.position, target_vec(bullet.target);
    int turns_left = 1;
    for (; turns_left <= bullet.ttl; ++turns_left) {
        Vec2D next_pos = pos + bullet.direction;
        if ((target_vec - pos) * (target_vec - next_pos) <= 0.0f) break;
        pos = next_pos;
    }
    Point center = turns_left <= bullet.ttl ? bullet.target : pos.get_square();
    turns_left = std::min(turns_left, bullet.ttl);

    std::vector<Point> squares;
    squares.reserve(9);
    for (int dy = -1; dy <= 1; ++dy)
        for (int dx = -1; dx <= 1; ++dx)
            if (Point p(center.x + dx, center.y + dy); map.is_inside(p))
                squares.push_back(p);
    return BombExplosion{center, turns_left, std::move(squares)};
}

std::vector<Point> get_hit_squares(const Bullet& bullet, const Map& map) {
    if (bullet.bullet_class == BulletClass::BombBullet) {
        auto exp = predict_bomb(bullet, map);
        return exp && exp->turns_left == 1 ? std::move(exp->squares) : std::vector<Point>{};
    }

    Point current = bullet.position.get_square();
    if (!map.is_inside(current)) return {};

    Point last = (bullet.position + bullet.direction).get_square();
    return march(current, last, bullet.target, bullet.reduced_direction.x,
                 bullet.reduced_direction.y,
                 [&](const Point& p) { return map.blocks_bullets(p); });
}

bool World::is_visible(const Point& position) const {
    long long range = my_bot.stats.vision_range;
    auto dist2 = (position - my_bot.position).dist2();
    if (dist2 > range * range) return false;
    return ray_cast(my_bot.position, position, map,
                    [](const Point& p, const Map& m) {
                        return m.blocks_vision(p);
                    });
}
