#pragma once

#include <string>
#include <vector>
#include "map.h"
#include "tile.h"
#include "game.h"
#include "bot.h"

namespace observer{
    /// @brief Create json string representation of map
    /// @param map map to be marshalled
    /// @return Json string representing the map
    std::string marshall_map(const Map&);

    /// @brief Create json string representation of bots
    /// @param bots list of bots to be marshalled
    /// @return Json list of dicts representing the bots
    std::string marshall_bots(const std::vector<Bot*>&);

    /// @brief Create json string representation of bullet
    /// @param  bullet bullet to be marshalled
    /// @return Json string representing the bullet
    std::string marshall_bullets(const std::set<Bullet*>);
};

namespace client{
    // TODO not implemented
    /// @brief Create string representation of map for client
    /// @param map map to be marshalled
    /// @return String representation of the map
    std::string marshall_map(const Map&);

    // TODO not implemented
    /// @brief Create string representation of tile for client
    /// @param tile tile to be marshalled
    /// @param score score of the tile
    /// @return String representation of the tile
    std::string marshall_tile(const TileType&, int);

    // TODO not implemented
    /// @brief Create string representation of bot for client
    //// @param bot bot to be marshalled
    /// @return String representation of the bot
    std::string marshall_bot(const Bot*);

    // TODO not implemented
    /// @brief Create string representation of bullet for client
    /// @param  bullet bullet to be marshalled
    /// @return String representation of the bullet
    std::string marshall_bullet(const Bullet*);
};