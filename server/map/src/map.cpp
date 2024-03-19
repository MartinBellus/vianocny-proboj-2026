#include "map.h"

using namespace std;

bool Map::is_inside(const Point& point) const {
    return point.x >= 0 && point.x < width && point.y >= 0 && point.y < height;
}

bool Map::is_solid(const Point& point) const {
    return !is_inside(point);
}

bool Map::is_transparent(const Point& point) const {
    return !is_inside(point);
}
