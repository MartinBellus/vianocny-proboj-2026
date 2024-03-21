#pragma once

#include <string>
#include <vector>
#include "map.h"
#include "tile.h"
#include "game.h"
#include "bot.h"

namespace observer{
    /// @brief Create json string representation of map
    /// @param Map map 
    /// @return Json string representing the map
    std::string marshall_map(const Map&);

    /// @brief Create json string representation of tile
    /// @param TileType tile 
    /// @param int tile score 
    /// @return Json string representing the tile
    std::string marshall_tile(const TileType&, int);

    /// @brief Create json string representation of bot
    //// @param Bot bot
    /// @return Json string representing the bot
    std::string marshall_player(const Bot&);

    /// @brief Create json string representation of bullet
    /// @param  Bullet bullet
    /// @return Json string representing the bullet
    std::string marshall_bullet(const Bullet&);

    /// @brief Create json string representation of game state
    /// @param Game game
    /// @return Json string of bullets and players
    std::string marshall_game_state(const Game&);
};

namespace player{
    // TODO not implemented
    /// @brief Create string representation of map for player
    /// @param Map map
    /// @return String representation of the map
    std::string marshall_map(const Map&);

    // TODO not implemented
    /// @brief Create string representation of tile for player
    /// @param TileType tile
    /// @param int tile score
    /// @return String representation of the tile
    std::string marshall_tile(const TileType&, int);

    // TODO not implemented
    /// @brief Create string representation of bot for player
    //// @param Bot bot
    /// @return String representation of the bot
    std::string marshall_player(const Bot&);

    // TODO not implemented
    /// @brief Create string representation of bullet for player
    /// @param  Bullet bullet
    /// @return String representation of the bullet
    std::string marshall_bullet(const Bullet&);

    // TODO not implemented
    /// @brief Create string representation of game state for player
    /// @param Game game
    /// @return String representation of the game state
    std::string marshall_game_state(const Game&);
};