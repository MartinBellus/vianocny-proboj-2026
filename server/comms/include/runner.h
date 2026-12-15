#pragma once

#include "helper_classes.h"
#include "bot.h"
#include "bullet.h"
#include "protocol.h"
#include "ping.h"
#include "zone.h"
#include <expected>
#include <set>
#include <map>
#include <utility>

class Runner{
public:
    Runner(){};
    
    /// @brief Sends basic data to bot (map on first init, bot data) and get his class
    /// @param bot_name Full name of the bot
    /// @param team_id
    /// @param map
    /// @param zones
    /// @param spawn_info
    /// @param turn_num
    /// @param send_map Whether to include the MAP block (true on first init, false on respawns)
    /// @return Class id or error code
    std::expected<unsigned, unsigned> init_player(const std::string&, int, const Map&, const std::vector<Zone>&, const std::vector<std::pair<Point, PlayerID>>&, unsigned, bool send_map = true);

    /// @brief Sends map data and player data to observer
    /// @param map
    void init_observer(const Map&, const std::vector<Zone>&, const std::vector<Bot*>&);

    /// @brief Sends game state to bot, reads his response and parses it
    /// @param current_bot 
    /// @param map 
    /// @param visible_bots 
    /// @param visible_bullets 
    /// @param pings 
    /// @param zones
    /// @param turn_num 
    /// @return Parsed Turn struct or error code
    std::expected<Turn, unsigned> get_bot_turn(const Bot*, const Map&, const
        std::vector<Bot*>&, const std::vector<Bullet*>&, const std::vector<Ping>&,
        const std::vector<Zone>&, unsigned);

    /// @brief Sends turn data to observer
    /// @param map
    /// @param bots
    /// @param bullets
    /// @param pings
    /// @param scores
    /// @param turn_num
#ifdef ENABLE_DEBUG_DRAW
    void send_turn_to_observer(const Map&, const std::vector<Bot*>&, const std::set<Bullet*>&, const std::vector<Ping>&, const std::map<std::string,int>&, const std::vector<DebugDraw>&, unsigned);
#else
    void send_turn_to_observer(const Map&, const std::vector<Bot*>&, const std::set<Bullet*>&, const std::vector<Ping>&, const std::map<std::string,int>&, unsigned);
#endif

    /// @brief Sends scores after game ends
    /// @param scores Map of player names and their scores 
    void send_scores(const std::map<std::string, int>&);

    /// @brief Pause a player's process (with optional retries for startup race)
    bool pause_player(const std::string& bot_name, bool retry_startup = false);

    /// @brief Resume a paused player's process
    void resume_player(const std::string& bot_name);
private:
    /// @brief Request and read response from player
    /// @param player_name 
    /// @param status 
    /// @param timeout_multiplier Optional timeout multiplier sent to runner when != 1.0
    /// @return data_stream containing player's response
    data_stream read_player(const std::string&, runner::Status&, double timeout_multiplier = 1.0);
};