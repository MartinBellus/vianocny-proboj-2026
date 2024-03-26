#pragma once

#include <string>
#include <vector>
#include "map.h"
#include "tile.h"
#include "game.h"
#include "bot.h"
#include "ping.h"

namespace observer{
    /// @brief Create json string representation of map
    /// @param map map to be marshalled
    /// @return List of dict representing the map
    std::string marshall_map(const Map&);

    /// @brief Create json string representation of bots
    /// @param bots list of bots to be marshalled
    /// @return Json list of dicts representing the bots
    std::string marshall_bots(const std::vector<Bot*>&);

    /// @brief Create json string representation of bullets
    /// @param  bullets bullets to be marshalled
    /// @return Json list representing the bullets
    std::string marshall_bullets(const std::set<Bullet*>);

    /// @brief Create json string representation of pings
    /// @param pings pings to be marshalled 
    /// @return 
    std::string marshall_pings(const std::vector<Ping>&);
};

/// @brief Helper namespace for client marshall functions
/// @warning Header begins with TYPE SIZE (number of lines)
namespace client{
    /// @brief Create string representation of map for client
    /// @param map map to be marshalled
    /// @return Header followed by string representation of tile matrix
    /// @warning Ends with newline character
    std::string marshall_map(const Map&);

    /// @brief Create string representation of bots for client
    /// @param bots bots to be marshalled
    /// @return Header followed by string representation of each bot
    /// @warning Ends with newline character
    std::string marshall_visible_bots(const std::vector<Bot*>&);

    /// @brief Create string representation of bullets for client
    /// @param  bullets bullets to be marshalled
    /// @return Header followed by string representation of each bullet
    /// @warning Ends with newline character
    std::string marshall_visible_bullets(const std::vector<Bullet*>&);

    /// @brief Create string representation of visible points for client
    /// @param visible_points 
    /// @return Header followed by string representation of each point
    /// @warning Ends with newline character
    std::string marshall_visible_points(const std::vector<Point>&);

    /// @brief Create string representation of pings for client
    /// @param team_pings 
    /// @return Header followed by string representation of each ping
    /// @warning Ends with newline character
    std::string marshall_pings(const std::vector<Ping>&);

    /// @brief Create string representation of my bot for client
    /// @param bot my bot 
    /// @return Header followed by string representation of my bot
    /// @warning Ends with newline character
    std::string marshall_my_bot(const Bot*);
};