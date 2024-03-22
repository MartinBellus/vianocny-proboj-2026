#pragma once

#include "helper_classes.h"
#include "bot.h"
#include "bullet.h"
#include <optional>
#include <set>

class Runner{
public:
    Runner(){};
    
    /// @brief Sends basic data to bot (map, bot data)
    /// @param bot Pointer to bot to be initialized
    /// @param map
    void init_player(const Bot*, const Map&);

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
    std::optional<data_stream> get_bot_turn(const Bot*, const Map&, const std::set<Bullet*>&, unsigned);

    // TODO add pings
    /// @brief Sends turn data to observer
    /// @param map
    /// @param bots
    /// @param bullets
    /// @param pings
    void send_turn_to_observer(const Map&, const std::vector<Bot*>&, const std::set<Bullet*>&);
};