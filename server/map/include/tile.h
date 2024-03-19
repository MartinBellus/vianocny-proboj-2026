#pragma once

#include <map>

enum class TileType{
    EMPTY,
    WALL,
    WATER,
    BUSH
};

/// @brief Map of tile properties, blocks 0b001 - vision, 0b010 - movement, 0b100 - bullet
std::map<TileType, int> tile_properties = {
    {TileType::EMPTY, 0b000},
    {TileType::WALL, 0b111},
    {TileType::WATER, 0b010},
    {TileType::BUSH, 0b001}
};