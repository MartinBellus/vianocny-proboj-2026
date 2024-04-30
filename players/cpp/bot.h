#pragma once

#include "proboj.h"

/// @brief struct reprezentujuci bota
class Bot{
public:
    /// @brief Process init
    /// @param map
    /// @param turn_num
    /// @return class id (always should be `1`)
    BotClass get_init(const World&, int);

    /// @brief Process turn
    /// @param world information about the game
    /// @param turn_num
    /// @return bot's actions in this turn
    Turn get_turn(const World&, int);
};