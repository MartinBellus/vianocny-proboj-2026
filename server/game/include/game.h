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

    /// @brief Begin the game.
    void run();

    /// @brief Do one 
    void tick();

    void game_end();

// protected:
    std::vector<Bot> bots;
    std::set<Bullet> bullets;
    Map map;
};

std::expected<Game, unsigned> game_factory(std::vector<std::string>, std::string);