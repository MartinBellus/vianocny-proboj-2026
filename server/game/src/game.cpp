#include <random>
#include <algorithm>
#include <cstdlib>
#include <set>
#include <utility>

#include "game.h"
#include "map.h"
#include "shooter_bot.h"
#include "healer_bot.h"
#include "helper_classes.h"
#include "bomber_bot.h"
#include "miner_bot.h"
#include "ping.h"
#include "string"
#include "spawn_positions.h"

using namespace std;

Game::Game(const vector<BotName> &bot_names, const Map& map, int turn_limit, int seed)
    : map(map), bot_positions(map.get_width(), map.get_height()), runner(Runner()), turn_limit(turn_limit){

        std::cerr << "Seed: " << seed << "\n";

        auto rng = std::default_random_engine {static_cast<std::default_random_engine::result_type>(seed)};

        auto bot_names_cp = bot_names;

        std::shuffle(bot_names_cp.begin(), bot_names_cp.end(), rng);

        std::map<std::string, PlayerID> player_ids;
        
        std::map<PlayerID, std::vector<BotID>> bots_by_owner;
        
        unsigned player_ctr = 0;
        unsigned bot_ctr = 0;
        
        for(auto& [bot, owner, team_id] : bot_names_cp){
            all_bot_names.push_back(bot);

            cerr << "Bot named " << bot << " owned by " << owner << "_" << team_id << ", ID: " << bot_ctr << endl;
            if(!player_ids.contains(owner)){
                player_ids[owner] = (PlayerID) player_ctr++;
            }

            bots_by_owner[player_ids[owner]].push_back((BotID)bot_ctr);

            bot_owners[(BotID)bot_ctr] = player_ids[owner];
            bot_team_ids[(BotID)bot_ctr] = static_cast<unsigned>(team_id);

            dead_bots.emplace((BotID)bot_ctr++ , player_ids[owner], bot, owner, 0);
            
            
        }
        

        for(auto& [player, id]: player_ids){
            players[id] = Player(id, player);
        }
        
        std::vector<std::vector<BotID>> bot_teams;
        for(auto& [_, bots] : bots_by_owner){
            bot_teams.push_back(bots);
        }
        
        auto spawn_squares = map.get_spawn_info();
        
        spawn_positions.init(spawn_squares, bot_teams);
}

Game::~Game() {
    for (auto& [id, bot] : bots) {
        delete bot;
    }
    for (auto* bullet : bullets) {
        delete bullet;
    }
}

void Game::run() {
    turn = 0;

    for (const auto& bot_name : all_bot_names) {
        runner.pause_player(bot_name, /*retry_startup=*/true);
    }

    spawn_zones();

    process_respawns();

    vector<Bot*> bot_ptrs;
    for(auto& [id, bot] : bots){
        bot_ptrs.push_back(bot);
    }
    runner.init_observer(map, zones, bot_ptrs);

    mainloop();
    game_end();
}

void Game::mainloop() {
    for(turn = 0; turn < turn_limit; turn++) {
        tick();
    }
}

void Game::game_end() {
    std::map<std::string, int> scores;
    for(auto& [id, player]:players) {
        scores[player.get_name()] = player.get_score();
    }
    runner.send_scores(scores);
}

void Game::tick(){
    
    cerr << "\n\n Turn " << turn << "\n\n";

#ifdef ENABLE_DEBUG_DRAW
    debug_draws.clear();
#endif
    
    process_bullets();
    purge_dead_bots();
    process_respawns();
    purge_dead_bots();
    process_zones();
    process_bot_turns();
    update_pings();
    purge_dead_bots();

    send_to_observer();
    purge_bullets();
}

void Game::send_to_observer() {
    vector<Bot*> bot_ptrs;
    for(auto& [id, bot] : bots){
        bot_ptrs.push_back(bot);
    }
    vector<Ping> pings;

    #ifdef SHOW_PINGS_IN_OBSERVER
        for(auto& [id, player] : players) {
            auto players_pings = player.get_pings();
            pings.insert(pings.end(), players_pings.begin(), players_pings.end());
        }
    #endif

    std::map<string, int> scores;
    for(auto& [id, player]:players) {
        scores[player.get_name()] = player.get_score();
    }
#ifdef ENABLE_DEBUG_DRAW
    runner.send_turn_to_observer(map, bot_ptrs, bullets, pings, scores, debug_draws, turn);
#else
    runner.send_turn_to_observer(map, bot_ptrs, bullets, pings, scores, turn);
#endif
}

void Game::spawn_zones() {
    // TODO magic constant 5 - zone radius
    constexpr unsigned ZONE_RADIUS = 7;

    unsigned zone_id_ctr = 1;
    for(auto [position, score] : map.get_zone_info()) {
        auto zone = Zone(position, ZONE_RADIUS, zone_id_ctr++, score);
        zones.push_back(zone);
    }
}


void Game::process_bullets(){
    for(auto& bullet : bullets){
        std::vector<BotID> hits = bullet->tick(map, bot_positions);
        for(auto& hit : hits){
            
            bots[hit]->take_damage(bullet);
        }
    }
}

void Game::purge_bullets() {
    // purge dead bullets
    std::set<Bullet *> new_bullets;
    for(auto& bullet : bullets){
        if(bullet->is_alive()){
            new_bullets.insert(bullet);
        } else {
            delete bullet;
        }
    }

    bullets = new_bullets;
}


void Game::process_respawns(){
    while(!dead_bots.empty()){
        DeadBot t = dead_bots.top();
        if(t.respawn_time <= turn){
            dead_bots.pop();
            spawn_bot(t);
        } else {
            break;
        }
    }
}

void Game::process_zones(){
    for(auto& zone : zones){
        auto points = zone.tick(bot_positions);

        for(auto &[player, pts] : points) {
            players[player].add_score(pts);
        }

    }
}

void Game::spawn_bot(const DeadBot& dead_bot){
    
    cerr << "Spawning bot " << dead_bot.bot_name << " for player " << players[dead_bot.owner_id].get_name() << "\n";

    Point spawn_position = spawn_positions.get_position(dead_bot.bot_id);

    // Check if the spawnpoint (3x3 area) is occupied before sending INIT to the client
    constexpr int SPAWN_HALF = 1;
    std::set<BotID> blocking_bots;
    for (Point pos : points_in_rectangle(spawn_position - Point(SPAWN_HALF, SPAWN_HALF),
                                         spawn_position + Point(SPAWN_HALF, SPAWN_HALF))) {
        auto content = bot_positions.get_bot(pos);
        if (content.has_value() && content.value() != dead_bot.bot_id) {
            blocking_bots.insert(content.value());
        }
    }
    if (!blocking_bots.empty()) {
        for (auto botid : blocking_bots) {
            bots[botid]->kill();
        }
        DeadBot new_bot(dead_bot.bot_id, dead_bot.owner_id, dead_bot.bot_name,
                        players[dead_bot.owner_id].get_name(), turn + 1);
        dead_bots.push(new_bot);
        return;
    }

    auto& mp = spawn_positions.dump_data();
    std::vector<std::pair<Point, PlayerID>> spawn_info;

    for(auto i:mp) {
        spawn_info.emplace_back(i.second, bot_owners[i.first]);
    }

    bool send_map = !initialized_bots.contains(dead_bot.bot_id);
    auto res = runner.init_player(dead_bot.bot_name, (int)dead_bot.owner_id, map, zones, spawn_info, turn, send_map);
    if(!res.has_value()){
        cerr << "Bot initialization failed\n";
        return;
    }  // if bot failed to initialize, it will not be spawned nor added to respawn queue
    initialized_bots.insert(dead_bot.bot_id);
    
    unsigned bot_class = res.value();

    expected<Bot*,std::vector<BotID>> bot;

    switch(bot_class){
        case 1:
            bot = ShooterBot::make(dead_bot.bot_name, dead_bot.bot_id, dead_bot.owner_id, spawn_position, map, bot_positions);
            break;
        case 2:
            bot = HealerBot::make(dead_bot.bot_name, dead_bot.bot_id, dead_bot.owner_id, spawn_position, map, bot_positions);
            break;
        case 3:
            bot = BomberBot::make(dead_bot.bot_name, dead_bot.bot_id, dead_bot.owner_id, spawn_position, map, bot_positions);
            break;
        case 4:
            bot = MinerBot::make(dead_bot.bot_name, dead_bot.bot_id, dead_bot.owner_id, spawn_position, map, bot_positions);
            break;
        default:
            cerr << "Invalid bot class : " << bot_class << ", spawning failed\n";
            return; // invalid bot class -> do not spawn
    }

    if(!bot.has_value()) {
        if(bot.error().empty()) cerr << "SERVER ERROR : Failed to instantiate bot object - intersects wall \n";
        else {
            for(auto botid : bot.error()) {
                bots[botid]->kill();
            }
            DeadBot new_bot = DeadBot(dead_bot.bot_id, dead_bot.owner_id, dead_bot.bot_name, players[dead_bot.owner_id].get_name(), turn + 1);
            dead_bots.push(new_bot);
        }
        return;
    }
    
    bots[dead_bot.bot_id] = bot.value();
}

void Game::purge_dead_bots(){
    
    constexpr unsigned RESPAWN_PERIOD = 8;

    std::map<BotID, Bot *> new_bots;
    for(auto& [id, bot] : bots){
        if(bot->is_alive()){
            new_bots[id] = bot;
        } else {
            bot->die(bot_positions);

            DeadBot dead_bot = DeadBot(id, bot->get_owner(), bot->get_bot_name(), players[bot->get_owner()].get_name(), turn + RESPAWN_PERIOD);
            
            dead_bots.push(dead_bot);
            
            cerr << "Bot " << bot->get_bot_name() << " died\n";

            delete bot;
        }
    }
    bots = new_bots;
}

void Game::process_bot_turn_move(const BotID id, const Turn::MoveTurn turn) {
    Bot* bot = bots[id];

    const Point dest = Point(turn.x, turn.y);

    auto response = bot->move(dest, map, bot_positions);

    if(!response.has_value()) {
        const char* errors[] = {"unused", "too far", "blocked by wall", "blocked by another bot"};

        cerr << "Bot " << bot->get_bot_name() << " failed to move: " << errors[response.error()] << "\n";

        return;
    }

    const Point destination = response.value();

    cerr << "Bot " << bot->get_bot_name() << " moved to " << destination.x << ", " << destination.y << "\n";
}

void Game::process_bot_turn_shoot(const BotID id, const Turn::ShootTurn turn) {
    Bot* bot = bots[id];

    constexpr long long MAX_SHOOT_COORD = 100000000LL;
    if (std::llabs((long long)turn.x) > MAX_SHOOT_COORD ||
        std::llabs((long long)turn.y) > MAX_SHOOT_COORD) {
        cerr << "Bot " << bot->get_bot_name() << " failed to shoot: coordinates out of bounds\n";
        return;
    }

    const Point dest = Point(turn.x, turn.y);

    auto response = bot->shoot(dest);

    if(!response.has_value()) {
        const char* errors[] = {"unused", "cooldown", "attempt to shoot at own position"};

        cerr << "Bot " << bot->get_bot_name() << " failed to shoot: " << errors[response.error()] << "\n";

        return;
    }

    auto bullet = response.value();

    bullets.insert(bullet);

    cerr << "Bot " << bot->get_bot_name() << " shot at " << dest.x << ", " << dest.y << "\n";
}

void Game::process_bot_turn_ping(const BotID id, const Turn::PingPosition turn) {

    constexpr unsigned MAX_PING_VALUE = 4;

    const Bot* bot = bots[id];

    const PlayerID owner = bot->get_owner();

    if(turn.value > MAX_PING_VALUE){
        #ifdef SHOW_PINGS_IN_OBSERVER
        cerr << "Bot " << bot->get_bot_name() << " tried to ping with value " << turn.value << " which is too high\n";
        #endif
        return;
    }

    const Point dst(turn.x, turn.y);

    if(!map.is_inside(dst)){
        #ifdef SHOW_PINGS_IN_OBSERVER
        cerr << "Bot " << bot->get_bot_name() << " tried to ping outside map at " << dst.x << ", " << dst.y << "\n";
        #endif
        return;
    }

    players[owner].add_ping(dst, turn.value, id, bot_team_ids[id]);

#ifdef SHOW_PINGS_IN_OBSERVER
    cerr << "Bot " << bot->get_bot_name() << " pinged at " << dst.x << ", " << dst.y << " with value " << turn.value << "\n";
#endif
}

void Game::process_bot_turns(){
    for(auto& [id, bot] : bots){
        process_bot_turn(id);
    }
}

void Game::process_bot_turn(const BotID id){
    
    Bot* bot = bots[id];

    cerr << "Bot " << bot->get_bot_name() << " is taking is turn\n";
    
    // TODO add bots that just shot in bush or are close enough
    auto visible_bots_s = bot->get_visible_bots(map, bot_positions);
    vector<Bot*> visible_bots;
    for(auto i:visible_bots_s) visible_bots.push_back(bots[i]);

    vector<Bullet*> visible_bullets = bot->get_visible_bullets(map, bullets);

    Player& player = players[bot->get_owner()];

    vector<Ping> pings = player.get_pings();

    auto response = runner.get_bot_turn(bot, map, visible_bots, visible_bullets, pings, zones, turn);

    if(!response.has_value()) {
        cerr << "Invalid turn response - code " << response.error() << "\n";
        bot->tick();
        return;
    }

    auto turn = response.value();

    // process shooting

    if(turn.shoot.has_value()) {
        auto shoot = turn.shoot.value();

        process_bot_turn_shoot(id, shoot);
    }

    // process moving

    if(turn.move.has_value()) {
        auto move = turn.move.value();

        process_bot_turn_move(id, move);

    }


    // process pinging

    if(turn.ping.has_value()) {
        auto ping = turn.ping.value();

        process_bot_turn_ping(id, ping);
    }

#ifdef ENABLE_DEBUG_DRAW
    for(const auto& dot : turn.debug_dots) {
        debug_draws.push_back({DebugDraw::Type::Dot, dot.x, dot.y, 0.0f, 0.0f, dot.color, id, bot->get_owner()});
    }
    for(const auto& line : turn.debug_lines) {
        debug_draws.push_back({DebugDraw::Type::Line, line.x1, line.y1, line.x2, line.y2, line.color, id, bot->get_owner()});
    }
#endif

    bot->tick();
}

void Game::update_pings(){
    for(auto& [id, player] : players){
        player.update_pings();
    }
}

expected<Game, unsigned> game_factory(const vector<string>& players, const string& map_path, int turn_limit, int seed){
    const char delimiter = '_';
    auto map = decode_map(map_path);

    if(!map.has_value()){
        cerr << "Could not load map" << endl;
        return unexpected(1);
    }

    vector<BotName> bots;
    for(auto& player : players){
        size_t delimiter_pos = player.rfind(delimiter);
        if(delimiter_pos == string::npos){
            cerr << player << endl;
            cerr << "Invalid player name format" << endl;
            return unexpected(2);
        }
        string team_name = player.substr(0, delimiter_pos);
        unsigned bot_id = stoul(player.substr(delimiter_pos + 1));

        bots.push_back({player, team_name, (BotID) bot_id});
    }

    return Game(bots, map.value(), turn_limit, seed);
}