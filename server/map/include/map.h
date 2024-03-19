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

    /// @brief Check if given point is inside the map.
    /// @param  Point point
    /// @return `true` if the point is inside the map, otherwise `false`
    bool is_inside(const Point&) const;

    /// @brief Check if given point is transparent.
    /// @param Point point
    /// @return `true` if the point is transparent, otherwise `false`
    bool is_transparent(const Point&) const;

    /// @brief Check if given point can be walked on.
    /// @param  Point point
    /// @return `true` if the point is solid, otherwise `false`
    bool is_solid(const Point&) const;

    /// @brief Check if given point blocks bullets.
    /// @param Point point 
    /// @return `true` if the point blocks bullets, otherwise `false`
    bool is_blocking(const Point&) const;

    /// @brief Print map to the console
    void print() const;

    /// @brief Get the width of the map.
    unsigned get_width() const {return width;}

    /// @brief Get the height of the map.
    unsigned get_height() const {return height;}

    /// @brief Get the tile type at given point.
    /// @param Point point
    /// @return TileType at given point or error code if the point is outside the map
    std::expected<TileType, unsigned> tile_at(const Point&) const;

    /// @brief Get the score at given point.
    /// @param Point point
    /// @return Score at given point or error code if the point is outside the map
    std::expected<int, unsigned> score_at(const Point&) const;

    friend std::expected<Map, unsigned> decode_map(std::string);

protected:
    const unsigned width;
    const unsigned height;
    std::vector<std::vector<TileType>> tiles;
    std::vector<std::vector<int>> scoring_zones;
};

// TODO netusim, preco to tu musi byt

/// @brief Open `filename` and decode map from it.
/// @param string filename 
/// @return Initialized `Map` object or error code
std::expected<Map, unsigned> decode_map(std::string);