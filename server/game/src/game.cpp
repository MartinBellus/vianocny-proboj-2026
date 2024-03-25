#include <random>
#include <algorithm>

#include "game.h"
#include "map.h"
#include "shooter_bot.h"
#include "helper_classes.h"

using namespace std;

Game::Game(const vector<std::tuple<std::string, std::string, unsigned>> &bot_names, const Map& map)
    : map(map), bot_positions(map.get_width(), map.get_height()), runner(Runner()){

        std::map<std::string, PlayerID> player_ids;
        
        unsigned player_ctr = 0;
        
        for(auto& [bot, owner, id] : bot_names){
            if(player_ids.find(owner) == player_ids.end()){
                player_ids[owner] = (PlayerID) player_ctr++;
            }

            dead_bots.push(DeadBot((BotID)id, player_ids[owner], bot, owner, 0));
            
        }

        for(auto& [player, id]: player_ids){
            players[id] = Player(id, player);
        }

}

void Game::tick(){
    
    cerr << "\n\n Turn " << turn << "\n\n";
    
    // TODO decide order of actions
    process_bullets();
    process_respawns();
    process_zones();
    process_bot_turns();
    update_pings();
    purge_dead_bots();
    turn++;
}

void Game::process_bullets(){
    for(auto& bullet : bullets){
        std::vector<BotID> hits = bullet->tick(map, bot_positions);
        for(auto& hit : hits){
            
            bots[hit]->take_damage(bullet);
        }
    }
    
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
            spawn_bot(t);
            dead_bots.pop();
        } else {
            break;
        }
    }
}

void Game::process_zones(){
    for(auto& zone : zones){
        auto points = zone.tick(bot_positions);
        
        for(auto& [bot_id, pts] : points){
            PlayerID owner = bots[bot_id]->get_owner();
            players[owner].add_score(pts);
        }
        
    }
}

void Game::spawn_bot(const DeadBot& dead_bot){
    
    cerr << "Spawning bot " << dead_bot.bot_name << " for player " << players[dead_bot.owner_id].get_name() << "\n";
    
    auto res = runner.init_player(dead_bot.bot_name, map);
    if(!res.has_value()){
        cerr << "Bot initialization failed\n";
        return;
    }  // if bot failed to initialize, it will not be spawned nor added to respawn queue
    
    unsigned bot_class = res.value();

    Bot* bot = nullptr;
    
    // TODO generate bot spawn position (and replace the current Point(0, 0) with it)
    switch(bot_class){
        case 0:
            bot = new ShooterBot(dead_bot.bot_name, dead_bot.bot_id, dead_bot.owner_id, Point(0, 0));
            break;
        default:
            cerr << "Invalid bot class, spawning failed\n";
            return; // invalid bot class -> do not spawn
    }
    
    bots[dead_bot.bot_id] = bot;
}

void Game::purge_dead_bots(){
    
    constexpr unsigned RESPAWN_PERIOD = 5;

    std::map<BotID, Bot *> new_bots;
    for(auto& [id, bot] : bots){
        if(bot->is_alive()){
            new_bots[id] = bot;
        } else {
            DeadBot dead_bot = DeadBot(id, bot->get_owner(), bot->get_bot_name(), players[bot->get_owner()].get_name(), turn + RESPAWN_PERIOD);
            
            dead_bots.push(dead_bot);
            
            cerr << "Bot " << bot->get_bot_name() << " died\n";

            delete bot;
        }
    }
    bots = new_bots;
}

void Game::process_bot_turns(){
    for(auto& [id, bot] : bots){
        process_bot_turn(id);
    }
}

void Game::process_bot_turn(const BotID id){
    
    Bot* bot = bots[id];

    cerr << "Bot " << bot->get_bot_name() << " is taking is turn\n";

    //TODO
}

void Game::update_pings(){
    for(auto& [id, player] : players){
        player.update_pings();
    }
}

expected<Game, unsigned> game_factory(vector<string> players, string map_path){
    const char delimiter = '_';
    auto map = decode_map(map_path);

    if(!map.has_value())
        return unexpected(1);

    vector<tuple<string, string, unsigned>> bots;
    for(auto& player : players){
        size_t delimiter_pos = player.find(delimiter);
        if(delimiter_pos == string::npos)
            return unexpected(2);
        data_stream player_data(player);
        string team_name;
        unsigned bot_id;
        getline(player_data, team_name, delimiter);
        player_data >> bot_id;

        bots.push_back({player, team_name, bot_id});
    }

    return Game(bots, map.value());
}