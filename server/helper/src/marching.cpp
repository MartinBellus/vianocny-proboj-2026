#include "marching.h"

using namespace std;

/// @brief Get all squares, that are intersected by line segment defined by `current`, `last`, `offset` and `reduced_dir`
/// @param current square, that bullet is currently in
/// @param last last square, that bullet will be in
/// @param offset any Point, whose middle lies on the line (bullet target can be used)
/// @param reduced_dir (dx, dy) in reduced form (gcd(dx, dy) = 1)
/// @param isBlocked function, that returns true if square is blocked
/// @return Vector of squares, that are intersected by the line segment in correct order
vector<Point> ray_marching(const Point& current, const Point& last, const Point& offset, const Point& reduced_dir, function <bool(const Point&)> isBlocked){
    int dx = reduced_dir.x, dy = reduced_dir.y;
    Point norm = reduced_dir.ort();

    if(dx == 0 && dy == 0)
        return {current};

    vector<Point> dir;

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
    vector<Point> ret{current}; 
    int step = cur.manhattan_dist();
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

        if(step%period != skip_mod)
            ret.push_back(cur + offset);

        if(isBlocked(cur + offset))
            break;
    }
    return ret;
}

vector<Point> update_bullet(const Bullet* bullet, function <bool(const Point&)> isBlocked){
    Point current = bullet->get_square();
    Vec2D _last = bullet->get_position() + bullet->get_direction();
    Point last = Point((int)round(_last.x), (int)round(_last.y));
    return ray_marching(current, last, bullet->get_target(), bullet->get_reduced_direction(), isBlocked);
}

Point ray_cast(const Point& source, const Point& dest, function <bool(const Point&)> isBlocked, int range){
    int dx = (dest - source).x, dy = (dest - source).y;
    Point norm = Point(dx, dy).ort();

    if(dx == 0 && dy == 0)
        return source;

    int _gcd = gcd(abs(dx), abs(dy));
    int skip_mod = 1<<30, base_dx = abs(dx)/_gcd, base_dy = abs(dy)/_gcd;
    int period = base_dx + base_dy;
    if(base_dx%2 && base_dy%2)
        skip_mod = (base_dx + base_dy)/2;

    vector<Point> dir;

    if(dx != 0)
        dir.push_back({dx/abs(dx), 0});
    if(dy != 0)
        dir.push_back({0, dy/abs(dy)});

    Point cur(0,0) ;
    int step = 0;
    while(cur != dest-source){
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

        if(cur.dist2() > (long long) range*range)
            break;

        if(step%period != skip_mod && isBlocked(cur + source))
            break;
    }
    return cur + source;
}

vector<Point> fov(const Point& source,int range, function <bool(const Point&)> isBlocked){
    vector<Point> ret;
    for(int x = -range; x <= range; x++){
        for(int y = -range; y <= range; y++){
            Point off(x,y);
            if(off.dist2() > (long long) range*range)
                continue;
            Point end = ray_cast(source, source + off, isBlocked);
            if(end == source + off)
                ret.push_back(source + off);
        }
    }
    return ret;
}
