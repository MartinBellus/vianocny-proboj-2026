#include "helper.h"

// TODO otestovat
bool ray_cast(const Point& start, const Point& end, const Map& map, std::function<bool(const Point&, const Map&)> isBlocking){
    int dx = (end - start).x, dy = (end - start).y;
    Point norm = Point(dx, dy).ort();

    if(isBlocking(end, map))
        return 0;

    if(dx == 0 && dy == 0)
        return 1;

    int _gcd = gcd(dx, dy);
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

// TODO otestovat
std::vector<Point> get_squares(const Point& start, const Point& end){
    int dx = (end - start).x, dy = (end - start).y;
    Point norm = Point(dx, dy).ort();

    if(dx == 0 && dy == 0)
        return start;

    int _gcd = gcd(dx, dy);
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
    return cur + start;
}