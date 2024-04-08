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
        : width(width), height(height), tiles(height, std::vector<TileType>(width)) {}

    /// @brief Check if given point is inside the map.
    /// @param  point
    /// @return `true` if the point is inside the map, otherwise `false`
    bool is_inside(const Point&) const;

    /// @brief Check if given point blocks vision
    /// @param point
    /// @return `true` if the point blocks vision, otherwise `false`
    bool blocks_vision(const Point&) const;

    /// @brief Check if given point blocks movement
    /// @param point
    /// @return `true` if the point blocks movement, otherwise `false`
    bool blocks_movement(const Point&) const;

    /// @brief Check if given point blocks bullets.
    /// @param point 
    /// @return `true` if the point blocks bullets, otherwise `false`
    bool blocks_bullets(const Point&) const;

    /// @brief Print map to the console
    void print() const;

    /// @brief Get the width of the map.
    unsigned get_width() const {return width;}

    /// @brief Get the height of the map.
    unsigned get_height() const {return height;}

    /// @brief Get the tile type at given point.
    /// @param point
    /// @return TileType at given point or error code if the point is outside of the map
    std::expected<TileType, unsigned> tile_at(const Point&) const;

    /// @brief Get spawn point positions and ???.
    std::vector<std::pair<Point,int>> get_spawn_info() const {return spawn_info;}

    /// @brief Get zone positions and scores.
    std::vector<std::pair<Point, int>> get_zone_info() const {return zone_info;}

    friend std::expected<Map, unsigned> decode_map(std::string);

    friend class Runner;

protected:
    const unsigned width;
    const unsigned height;
    std::vector<std::vector<TileType>> tiles;
    std::vector<std::pair<Point,int>> spawn_info;
    std::vector<std::pair<Point, int>> zone_info;
};

/// @brief Open `filename` and decode map from it.
/// @param string filename 
/// @return Initialized `Map` object or error code
std::expected<Map, unsigned> decode_map(std::string);