#include "helper.h"
#include <numeric>

bool ray_cast(const Point& start, const Point& end, const Map& map, std::function<bool(const Point&, const Map&)> isBlocking){
    int dx = (end - start).x, dy = (end - start).y;
    Point norm = Point(dx, dy).ort();

    if((dx == 0 && dy == 0) || isBlocking(start, map))
        return start == end;

    int _gcd = std::gcd(dx, dy);
    int skip_mod = 1<<30, base_dx = abs(dx)/_gcd, base_dy = abs(dy)/_gcd;
    int period = base_dx + base_dy;
    if(base_dx%2 && base_dy%2)
        skip_mod = (base_dx + base_dy)/2;

    std::vector<Point> dir;

    if(dx != 0)
        dir.push_back({dx/abs(dx), 0});
    if(dy != 0)
        dir.push_back({0, dy/abs(dy)});

    Point cur(0,0) ;
    int step = 0;
    while(cur != end-start){
        step++;
        int mn = 1<<30;
        Point nxt;
        for(Point d : dir){
            int dt = abs(dot(norm, cur + d));
            if(dt < mn){
                mn = dt;
                nxt = cur + d;
            }
        }

        cur = nxt;

        if(step%period != skip_mod && isBlocking(cur + start, map))
            break;
    }
    return cur + start == end;
}

std::vector<Point> get_squares(const Point& start, const Point& end){
    int dx = (end - start).x, dy = (end - start).y;
    Point norm = Point(dx, dy).ort();

    if(dx == 0 && dy == 0)
        return {start};

    int _gcd = std::gcd(dx, dy);
    int skip_mod = 1<<30, base_dx = abs(dx)/_gcd, base_dy = abs(dy)/_gcd;
    int period = base_dx + base_dy;
    if(base_dx%2 && base_dy%2)
        skip_mod = (base_dx + base_dy)/2;

    std::vector<Point> dir;

    if(dx != 0)
        dir.push_back({dx/abs(dx), 0});
    if(dy != 0)
        dir.push_back({0, dy/abs(dy)});

    Point cur(0,0) ;
    int step = 0;
    std::vector<Point> ret{start};
    while(cur != end-start){
        step++;
        int mn = 1<<30;
        Point nxt;
        for(Point d : dir){
            int dt = abs(dot(norm, cur + d));
            if(dt < mn){
                mn = dt;
                nxt = cur + d;
            }
        }

        cur = nxt;

        if(step%period != skip_mod)
            ret.push_back(cur + start);
    }
    return ret;
}

std::vector<Point> get_hit_squares(const Bullet& bullet, const Map& map){
    Point reduced_dir = bullet.reduced_direction;
    Point current = bullet.position.get_square();
    Point offset = bullet.target;
    Point last = (bullet.position + bullet.direction).get_square();
    int dx = reduced_dir.x, dy = reduced_dir.y;
    Point norm = reduced_dir.ort();

    if(!map.is_inside(current))
        return {};
    if((dx == 0 && dy == 0) || map.blocks_bullets(current))
        return {current};

    std::vector<Point> dir;

    if(dx != 0)
        dir.push_back({dx/abs(dx), 0});
    if(dy != 0)
        dir.push_back({0, dy/abs(dy)});

    dx = abs(dx);
    dy = abs(dy);

    int skip_mod = 1<<30;
    int period = dx + dy;
    if(dx%2 && dy%2)
        skip_mod = (dx + dy)/2;

    Point cur = current - offset;
    std::vector<Point> ret{current}; 
    int step = cur.manhattan_dist()%period;

    if(dot(cur, reduced_dir) < 0)
        step = period - step;

    while(cur != last - offset){
        step++;
        int mn = 1<<30;
        Point nxt;
        for(Point d : dir){
            int dt = abs(dot(norm, cur + d));
            if(dt < mn){
                mn = dt;
                nxt = cur + d;
            }
        }

        cur = nxt;

        if(step%period != skip_mod){
            ret.push_back(cur + offset);
            if (!map.is_inside(cur+offset) || map.blocks_bullets(cur + offset))
                break;
        }

    }
    return ret;
}


bool World::is_visible(const Point& position) const{
    return ray_cast(my_bot.position, position, map, [](const Point& p, const Map& m){return m.blocks_vision(p); });
}