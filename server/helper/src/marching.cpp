#include "marching.h"

using namespace std;

int gcd(int a, int b){
    if(a < b)
        swap(a, b);
    if(b == 0)
        return a;
    return gcd(b, a%b);
}

vector<Point> ray_marching(Point source, Point dest, function <bool(Point)> isBlocked, int range){
    int dx = (dest - source).x, dy = (dest - source).y;
    Point norm = Point(dx, dy).ort();

    if(dx == 0 && dy == 0)
        return {source};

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
    vector<Point> ret{source}; 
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

        if(cur.dist2() > (long long) range*range)
            break;

        cur = nxt;

        if(step%period != skip_mod)
            ret.push_back(cur + source);

        if(isBlocked(cur + source))
            break;
    }
    return ret;
}

Point ray_cast(Point source, Point dest, function <bool(Point)> isBlocked, int range){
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

        if(cur.dist2() > (long long) range*range)
            break;

        cur = nxt;

        if(step%period != skip_mod && isBlocked(cur + source))
            break;
    }
    return cur + source;
}

vector<Point> fov(Point source,int range, function <bool(Point)> isBlocked){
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
