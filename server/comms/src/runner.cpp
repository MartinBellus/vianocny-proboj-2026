#include "runner.h"
#include "protocol.h"
#include "marshall.h"
#include <string>
#include <iostream>

using namespace std;

void Runner::init_player(const Bot* bot, const Map&){
    string bot_name = bot->get_bot_name();
    data_stream payload;

    // TODO create payload

    runner::sendCommand("TO PLAYER" , {bot_name, "Player init"}, payload.str()); 
    runner::Status status;
    data_stream data = runner::read(status);
    if(status != runner::Status::Ok){
        cerr << "Player " << bot_name << " died during init" << endl;
    }
}

void Runner::init_observer(const Map& map, const vector<Bot*> &bots){
    data_stream payload;

    // TODO construct payload
    payload << "{";

    // Map info
    payload << "\"map\":" << observer::marshall_map(map) << ",";

    // Players info
    payload << "\"bots\":" << observer::marshall_bots(bots) << ",";

    // Bullets info
    payload << "\"bullets\":null" << ",";

    // Pings info
    payload << "\"pings\":null";

    payload << "}";
    
    runner::sendCommand("TO OBSERVER", payload.str());
}

void Runner::send_turn_to_observer(const Map& map, const vector<Bot*> &bots, const set<Bullet*> &bullets){
    data_stream payload;

    // TODO construct payload
    payload << "{";

    // Map info
    payload << "\"map\":" << observer::marshall_map(map) << ",";

    // Players info
    payload << "\"bots\":" << observer::marshall_bots(bots) << ",";

    // Bullets info
    payload << "\"bullets\":" << observer::marshall_bullets(bullets) << ",";

    // TODO pings
    // Pings info
    payload << "\"pings\":null";

    payload << "}";
    
    runner::sendCommand("TO OBSERVER", payload.str());
}

optional<data_stream> Runner::get_bot_turn(const Bot* bot, const Map& map, const set<Bullet*> &bullets, unsigned turn_num) {
    string bot_name = bot->get_bot_name();
    data_stream payload, log;
    log << "[STARTING TURN " << turn_num << "]" << endl;

    // TODO construct payload
    // My bot info
    // payload << client::marshall_bot(bot) << "\n";

    // Visible points
    vector<Point> visible_points = bot->get_visible(map);

    // Visible bots
    // Visible bullets
    // Teammate pings

    runner::sendCommand("TO PLAYER" , {bot_name, log.str()}, payload.str());


    runner::Status status;
    data_stream ret = runner::read(status);
    if(status != runner::Status::Ok){
        cerr << "Error in reading response from player " << bot_name << endl;
        return nullopt;
    }
    return ret;
}