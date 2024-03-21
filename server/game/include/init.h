#pragma once

#include <expected>
#include "protocol.h"
#include "game.h"
#include "bot.h"

std::expected<Game, unsigned> init();

std::expected<void, unsigned> init_bot(const Bot&, const Game&);