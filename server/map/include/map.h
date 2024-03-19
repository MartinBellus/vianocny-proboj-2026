#pragma once

#include <vector>
#include "tile.h"

class Map{
public: 
    /// @brief Constructor
    Map(const unsigned width, const unsigned height)
        : width(width), height(height), tiles(width, std::vector<TileType>(height)) {}
    /// @brief Check if the given point is transparent.
    /// @param Point point
    /// @return `true` if the point is transparent, otherwise `false`
    bool is_transparent(const Point&);

    /// @brief Check if given point is inside the map.
    /// @param  Point point
    /// @return `true` if the point is inside the map, otherwise `false`
    bool is_inside(const Point&);

    /// @brief Check if given point is solid.
    /// @param  Point point
    /// @return `true` if the point is solid, otherwise `false`
    bool is_solid(const Point&);

protected:
    const unsigned width;
    const unsigned height;
    std::vector<std::vector<TileType>> tiles;
    std::vector<std::vector<int>> scoring_zones;
};