#include "marching.h"
#include <cstdlib>
#include <limits>

using namespace std;

vector<Point> ray_marching(const Point& current, const Point& last, const Point& offset, const Point& reduced_dir, function <bool(const Point&)> isBlocked){
    long long dx = reduced_dir.x, dy = reduced_dir.y;
    Point norm = reduced_dir.ort();

    if((dx == 0 && dy == 0) || isBlocked(current))
        return {current};

    vector<Point> dir;

    if(dx != 0)
        dir.push_back({dx > 0 ? 1 : -1, 0});
    if(dy != 0)
        dir.push_back({0, dy > 0 ? 1 : -1});

    dx = std::llabs(dx);
    dy = std::llabs(dy);

    long long skip_mod = std::numeric_limits<long long>::max();
    long long period = dx + dy;
    if(dx%2 && dy%2)
        skip_mod = (dx + dy)/2;

    Point cur = current - offset;
    Point target_cur = last - offset;
    vector<Point> ret{current};
    long long step = (std::llabs((long long)cur.x) + std::llabs((long long)cur.y)) % period;

    if(dot(cur, reduced_dir) < 0)
        step = (period - step) % period;

    // Each step moves 1 Manhattan unit monotonically along dir; cap steps to guarantee termination
    // even if `last` does not lie on the discrete ray.
    long long max_steps = std::llabs((long long)last.x - current.x) + std::llabs((long long)last.y - current.y);
    long long steps_taken = 0;

    while(cur != target_cur && steps_taken < max_steps){
        step++;
        steps_taken++;
        long long mn = std::numeric_limits<long long>::max();
        Point nxt = cur + dir[0];
        for(Point d : dir){
            long long dt = std::llabs(dot(norm, cur + d));
            if(dt < mn){
                mn = dt;
                nxt = cur + d;
            }
        }

        cur = nxt;

        if(step%period != skip_mod){
            ret.push_back(cur + offset);
            if (isBlocked(cur + offset))
                break;
        }

    }
    return ret;
}

Point ray_cast(const Point& source, const Point& dest, function <bool(const Point&)> isBlocked, int range){
    long long dx = (long long)dest.x - source.x, dy = (long long)dest.y - source.y;

    if((dx == 0 && dy == 0) || isBlocked(source))
        return source;

    long long _gcd = std::gcd(std::llabs(dx), std::llabs(dy));
    long long skip_mod = std::numeric_limits<long long>::max();
    long long base_dx = std::llabs(dx)/_gcd, base_dy = std::llabs(dy)/_gcd;
    long long period = base_dx + base_dy;
    if(base_dx%2 && base_dy%2)
        skip_mod = (base_dx + base_dy)/2;

    vector<Point> dir;

    if(dx != 0)
        dir.push_back({dx > 0 ? 1 : -1, 0});
    if(dy != 0)
        dir.push_back({0, dy > 0 ? 1 : -1});

    Point cur(0,0);
    long long step = 0;
    long long max_steps = std::llabs(dx) + std::llabs(dy);
    while(((long long)cur.x != dx || (long long)cur.y != dy) && step < max_steps){
        step++;
        long long mn = std::numeric_limits<long long>::max();
        Point nxt = cur + dir[0];
        for(Point d : dir){
            Point cand = cur + d;
            long long dt = std::llabs(dy * (long long)cand.x - dx * (long long)cand.y);
            if(dt < mn){
                mn = dt;
                nxt = cand;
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
