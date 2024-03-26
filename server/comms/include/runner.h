#pragma once

#include "helper_classes.h"
#include "bot.h"
#include "bullet.h"
#include "protocol.h"
#include <expected>
#include <set>

class Runner{
public:
    Runner(){};
    
    /// @brief Sends basic data to bot (map, bot data) and get his class
    /// @param bot Pointer to bot to be initialized
    /// @param map
    /// @return Class id or error code
    std::expected<unsigned, unsigned> init_player(const std::string&, const Map&);

    /// @brief Sends map data and player data to observer
    /// @param map
    void init_observer(const Map&, const std::vector<Bot*>&);

    // TODO parse bot turn, create structs for different actions
    /// @brief Sends game state to bot and reads his response
    /// @param current_bot  
    /// @param map 
    /// @param bullets 
    /// @param turn_number 
    /// @return `data_stream` with bot's output or `std::nullopt` if error occured
    std::expected<Turn, unsigned> get_bot_turn(const Bot*, const Map&, const std::set<Bullet*>&, unsigned);

    // TODO add pings
    /// @brief Sends turn data to observer
    /// @param map
    /// @param bots
    /// @param bullets
    /// @param pings
    void send_turn_to_observer(const Map&, const std::vector<Bot*>&, const std::set<Bullet*>&);
private:
    /// @brief Request and read response from player
    /// @param player_name 
    /// @param status 
    /// @return data_stream containing player's response
    data_stream read_player(const std::string&, runner::Status&);
};