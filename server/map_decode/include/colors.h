#pragma once

#include <map>
#include "tile.h"
#include "bmp_decode.h"

/// @brief Map of pixels (R, G, B) to tile types and scores
std::map<Pixel, std::pair<TileType, int>> color_map = {
    {{0  , 0  , 0  }, {TileType::WALL , 0}},
    {{0  , 0  , 255}, {TileType::WATER, 0}},
    {{0  , 255, 0  }, {TileType::BUSH , 0}},
    {{255, 255, 255}, {TileType::EMPTY, 0}},
    {{255, 0  , 255}, {TileType::SPAWN, 0}},
    {{255, 0  , 0  }, {TileType::ZONE , 30}},
    {{255, 165, 0  }, {TileType::ZONE , 20}},
    {{255, 255, 0  }, {TileType::ZONE , 10}}
};