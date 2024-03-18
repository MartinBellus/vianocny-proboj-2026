#include "marching.h"

using namespace std;

vector<Point> ray_marching(Point source, Point dest, function <bool(Point)> isBlocked, int range){
    int dx = (dest - source).x, dy = (dest - source).y;
    Point norm = Point(dx, dy).ort();
    dx /= abs(dx);
    dy /= abs(dy);

    // for diagonal movement
    //vector<Point> dir{{dx,0}, {0,dy}, {dx,dy}};
    vector<Point> dir{{dx,0}, {0,dy}};
    Point cur(0,0) ;
    vector<Point> ret{source}; 
    while(cur != dest-source){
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
        ret.push_back(cur + source);

        if(isBlocked(cur + source))
            break;
    }
    return ret;
}

Point ray_cast(Point source, Point dest, function <bool(Point)> isBlocked, int range){
    int dx = (dest - source).x, dy = (dest - source).y;
    Point norm = Point(dx, dy).ort();
    dx /= abs(dx);
    dy /= abs(dy);

    // for diagonal movement
    // vector<Point> dir{{dx,0}, {0,dy}, {dx,dy}};
    vector<Point> dir{{dx,0}, {0,dy}};
    Point cur(0,0) ;
    while(cur != dest-source){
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

        if(isBlocked(cur + source))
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
