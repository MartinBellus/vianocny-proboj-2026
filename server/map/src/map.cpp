#include "map.h"

using namespace std;

bool Map::is_inside(const Point& point) const {
    return point.x >= 0 && point.x < width && point.y >= 0 && point.y < height;
}

// TODO placeholder
bool Map::is_solid(const Point& point) const {
    return !is_inside(point) || tile_properties.at(tiles[point.y][point.x]) & 0b010;
}

// TODO placeholder
bool Map::is_transparent(const Point& point) const {
    return !is_inside(point) || tile_properties.at(tiles[point.y][point.x]) & 0b001;
}

bool Map::is_blocking(const Point& point) const {
    return !is_inside(point) || tile_properties.at(tiles[point.y][point.x]) & 0b100;
}

expected<TileType, unsigned> Map::tile_at(const Point& point) const {
    if(!is_inside(point)){
        return unexpected(42);
    }
    return tiles[point.y][point.x];
}

expected<int, unsigned> Map::score_at(const Point& point) const {
    if(!is_inside(point)){
        return unexpected(42);
    }
    return scoring_zones[point.y][point.x];
}