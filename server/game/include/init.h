#pragma once

#include <expected>
#include "protocol.h"
#include "game.h"
#include "bot.h"

/// @brief Read config from runner and create `Game` object using `game_factory()`
/// @return Initialized `Game` object or error code
std::expected<Game, unsigned> init();