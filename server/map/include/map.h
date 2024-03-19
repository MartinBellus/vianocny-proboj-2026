#pragma once

#include <vector>
#include <string>
#include <expected>
#include "tile.h"
#include "point.h"

class Map{
public: 
    /// @brief Constructor
    Map(const unsigned width, const unsigned height)
        : width(width), height(height), tiles(height, std::vector<TileType>(width)), scoring_zones(height, std::vector<int>(width)) {}
    /// @brief Check if the given point is transparent.
    /// @param Point point
    /// @return `true` if the point is transparent, otherwise `false`
    bool is_transparent(const Point&) const;

    /// @brief Check if given point is inside the map.
    /// @param  Point point
    /// @return `true` if the point is inside the map, otherwise `false`
    bool is_inside(const Point&) const;

    /// @brief Check if given point is solid.
    /// @param  Point point
    /// @return `true` if the point is solid, otherwise `false`
    bool is_solid(const Point&) const;

    /// @brief Print map to the console
    void print() const;

    friend std::expected<Map, unsigned> decode_map(std::string);

protected:
    const unsigned width;
    const unsigned height;
    std::vector<std::vector<TileType>> tiles;
    std::vector<std::vector<int>> scoring_zones;
};

// TODO netusim, preco to tu musi byt
std::expected<Map, unsigned> decode_map(std::string);