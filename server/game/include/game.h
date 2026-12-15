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
#include "spawn_positions.h"

class Game{
public:
    /// @brief Game constructor
    /// @param bots list of parsed BotNames
    /// @param map
    /// @param turn_limit
    /// @param seed
    Game(const std::vector<BotName> &bots, const Map &map, int, int);
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    Game(Game&&) = default;
    Game& operator=(Game&&) = delete;
    ~Game();

    /// @brief Begin the game.
    void run();

    /// @brief Process one turn of the game.
    void tick();

    /// @brief Send results to runner and end the game.
    void game_end();

   protected:
    std::map<BotID, Bot *> bots;
    std::priority_queue<DeadBot> dead_bots;
    std::map<PlayerID, Player> players;
    std::set<Bullet *> bullets;
    std::vector<Zone> zones;
    std::map<BotID, PlayerID> bot_owners;
    std::map<BotID, unsigned> bot_team_ids;
    std::set<BotID> initialized_bots;
    std::vector<std::string> all_bot_names;
    Map map;
    Runner runner;
    BotPositions bot_positions;
    SpawnPositions spawn_positions;
#ifdef ENABLE_DEBUG_DRAW
    std::vector<DebugDraw> debug_draws;
#endif
    unsigned turn = 0;
    const unsigned turn_limit;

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
    void spawn_zones();
    void purge_bullets();
    void mainloop();
    void clear_spawnpoint(Point position);
};

/// @brief Create `Game` object from config
/// @param bot_names list of bot names recognized by the runner
/// @param map_path
/// @param turn_limit
/// @param seed (time(NULL) by default)
/// @return Initialized `Game` object or error code
std::expected<Game, unsigned> game_factory(const std::vector<std::string>&,
                                           const std::string&, int, int);