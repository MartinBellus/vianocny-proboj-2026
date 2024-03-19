#pragma once

#include <expected>
#include "protocol.h"
#include "game.h"

std::expected<Game, unsigned> init(runner::Status&);