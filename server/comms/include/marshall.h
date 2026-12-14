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
    /// @return List of pings
    std::string marshall_pings(const std::vector<Ping>&);

    /// @brief Create json string representation of zones
    /// @param zones zones to be marshalled 
    /// @return List of zones
    std::string marshall_zones(const std::vector<Zone>&);

    /// @brief Create json string representation of player scores
    /// @param scores 
    /// @return Dict {player : score}
    std::string marshall_scores(const std::map<std::string, int>&);

#ifdef ENABLE_DEBUG_DRAW
    /// @brief Create json string representation of local debug draw primitives
    /// @param debug_draws debug draw items collected in this turn
    /// @return Json list of debug draw dicts
    std::string marshall_debug_draws(const std::vector<DebugDraw>&);
#endif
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

    /// @brief Create string representation of zones
    /// @param zones 
    /// @return Header followed by string representation of each zone (coords, radius, owner)
    /// @warning Ends with newline character
    std::string marshall_zones(const std::vector<Zone>&);

    /// @brief Create string representation of spawn points
    /// @param spawn_points Pair (coords, team id)
    /// @param bot_id
    /// @param team_id
    /// @return Header followed by representation of spawn point (coords, team id)
    /// @warning Ends with newline character
    std::string marshall_spawn_info(const std::vector<std::pair<Point, PlayerID>>&, int, int);
};