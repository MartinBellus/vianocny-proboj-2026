#pragma once

#include <expected>
#include "protocol.h"
#include "game.h"
#include "bot.h"

/// @brief Read config from runner and create `Game` object using `game_factory()`
/// @return Initialized `Game` object or error code
std::expected<Game, unsigned> init();


// TODO mozno staci posielat mapu
/// @brief Send `Map` and `player_ind` to player
/// @param Bot bot 
/// @param Game game 
/// @return `void` or error code
std::expected<void, unsigned> init_bot(const Bot&, const Game&);