#pragma once

#include <string>
#include <vector>
#include <expected>
#include <set>
#include "bot.h"
#include "bullet.h"
#include "map.h"

struct Game{
public:
    Game(const std::vector<Bot> &bots, const Map &map) : bots(bots), map(map) {};

    // TODO not implemented
    /// @brief Begin the game.
    void run();

    // TODO not implemented
    /// @brief Do one 
    void tick();

    // TODO not implemented
    /// @brief Send results to runner and end the game.
    void game_end();

// protected:
    std::vector<Bot> bots;
    std::set<Bullet> bullets;
    Map map;
};

/// @brief Create `Game` object from config
/// @param vector<string> player names
/// @param string map path
/// @return 
std::expected<Game, unsigned> game_factory(std::vector<std::string>, std::string);