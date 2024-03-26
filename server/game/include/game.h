#pragma once

#include <expected>
#include <set>
#include <string>
#include <vector>
#include <queue>

#include "bot.h"
#include "bot_positions.h"
#include "bullet.h"
#include "map.h"
#include "player.h"
#include "runner.h"
#include "zone.h"

class Game{
public:
    /// @brief Game constructor
    /// @param bots list of tuples {bot_name, team_name, bot_id}
    /// @param map
    Game(const std::vector<std::tuple<std::string, std::string, unsigned>> &bots, const Map &map);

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
    std::map<BotID, Bot *> bots;
    std::priority_queue<DeadBot> dead_bots;
    std::map<PlayerID, Player> players;
    std::set<Bullet *> bullets;
    std::vector<Zone> zones;
    Map map;
    Runner runner;
    BotPositions bot_positions;
    unsigned turn = 0;
    
    void process_respawns();
    void spawn_bot(const DeadBot&);
    void process_bullets();
    void process_zones();
    void process_bot_turns();
    void process_bot_turn(const BotID);
    void update_pings();
    void purge_dead_bots();
    void process_bot_turn_move(const BotID, const Turn::MoveTurn);
    void process_bot_turn_shoot(const BotID, const Turn::ShootTurn);
    void process_bot_turn_ping(const BotID, const Turn::PingPosition);
    void send_to_observer();
};

/// @brief Create `Game` object from config
/// @param bot_names list of bot names recognized by the runner
/// @param map_path
/// @return Initialized `Game` object or error code
std::expected<Game, unsigned> game_factory(std::vector<std::string>,
                                           std::string);