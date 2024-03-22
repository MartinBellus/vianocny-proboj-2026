#pragma once

#include <string>
#include <vector>
#include <expected>
#include <set>
#include "bot.h"
#include "bullet.h"
#include "map.h"
#include "runner.h"

class Game{
public:
    Game(const std::vector<Bot*> &bots, const Map &map) : bots(bots), map(map), runner(Runner()) {};

    // TODO not implemented
    /// @brief Begin the game.
    void run();

    // TODO not implemented
    /// @brief Process one turn of the game.
    void tick();

    // TODO not implemented
    /// @brief Send results to runner and end the game.
    void game_end();

protected:
    std::vector<Bot*> bots;
    std::set<Bullet*> bullets;
    Map map;
    Runner runner;
};

/// @brief Create `Game` object from config
/// @param bot_names list of bot names recognized by the runner
/// @param map_path
/// @return Initialized `Game` object or error code
std::expected<Game, unsigned> game_factory(std::vector<std::string>, std::string);