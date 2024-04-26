#pragma once

#include "proboj.h"

/// @brief struct reprezentujuci bota
class Bot{
public:
    /// @brief Process init
    /// @param map
    /// @param turn_num
    /// @return class id (always should be `1`)
    int init(const Map&, int);

    /// @brief Process turn
    /// @param world information about the game
    /// @return bot's actions in this turn
    Turn turn(const World&);
};