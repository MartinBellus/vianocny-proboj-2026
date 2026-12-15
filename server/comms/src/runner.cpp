#include "runner.h"
#include "protocol.h"
#include "marshall.h"
#include <charconv>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <string>
#include <iostream>
#include <thread>

using namespace std;

#ifdef ENABLE_DEBUG_DRAW
namespace {
constexpr uint32_t DEFAULT_DEBUG_COLOR = 0xff0000u;

uint32_t parse_debug_color(data_stream& ss) {
    string token;
    if (!(ss >> token)) return DEFAULT_DEBUG_COLOR;
    const char* begin = token.data();
    const char* end = begin + token.size();
    int base = 10;
    if (token.size() > 2 && begin[0] == '0' && (begin[1] == 'x' || begin[1] == 'X')) {
        begin += 2;
        base = 16;
    }
    uint32_t value = DEFAULT_DEBUG_COLOR;
    auto [ptr, ec] = std::from_chars(begin, end, value, base);
    if (ec != std::errc{} || ptr != end) return DEFAULT_DEBUG_COLOR;
    return value & 0xFFFFFFu;
}
}  // namespace
#endif

namespace {
constexpr double FIRST_INIT_TIMEOUT_MULTIPLIER = 10.0;

struct ScopedResume {
    Runner& runner;
    const std::string& bot_name;
    ScopedResume(Runner& r, const std::string& name) : runner(r), bot_name(name) {
        runner.resume_player(bot_name);
    }
    ~ScopedResume() {
        runner.pause_player(bot_name);
    }
};
}  // namespace

bool Runner::pause_player(const string& bot_name, bool retry_startup) {
    const int max_attempts = retry_startup ? 20 : 1;
    for (int attempt = 0; attempt < max_attempts; ++attempt) {
        runner::Status status;
        runner::sendCommand("PAUSE PLAYER", {bot_name}, "");
        runner::read(status);
        if (status == runner::Status::Ok) {
            return true;
        }
        if (attempt + 1 < max_attempts) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
    return false;
}

void Runner::resume_player(const string& bot_name) {
    runner::Status status;
    runner::sendCommand("RESUME PLAYER", {bot_name}, "");
    runner::read(status);
}

data_stream Runner::read_player(const string& player, runner::Status& status, double timeout_multiplier){
    if (timeout_multiplier != 1.0) {
        data_stream mult;
        mult << timeout_multiplier;
        runner::sendCommand("READ PLAYER", {player, mult.str()}, "");
    } else {
        runner::sendCommand("READ PLAYER", {player}, "");
    }
    return runner::read(status);
}

expected<unsigned, unsigned> Runner::init_player(const string& bot_name,
    int team_id, const Map& map, const vector<Zone>& zones, const vector<pair<Point, PlayerID>>& spawn_info, unsigned turn_num, bool send_map){

    const char delim = '_';

    data_stream payload;
    runner::Status status;

    size_t delim_pos = bot_name.rfind(delim);
    int bot_id = stoi(bot_name.substr(delim_pos + 1));

    payload << "INIT " << turn_num << "\n";

    // Map info (only sent on first init)
    if (send_map) {
        payload << client::marshall_map(map);
    }

    // Spawn point info (my team id, my bot id, spawn point locations)
    payload << client::marshall_spawn_info(spawn_info, bot_id, team_id);

    // Zone info (position, radius, owner_id)
    payload << client::marshall_zones(zones);

    ScopedResume guard(*this, bot_name);

    runner::sendCommand("TO PLAYER" , {bot_name, "Player init"}, payload.str());
    runner::read(status);
    if(status != runner::Status::Ok){
        cerr << "Runner could not send data to " << bot_name << endl;
        return unexpected(1);
    }

    // get bot class (give extra time on first init for startup + map parsing/precomputation)
    const double timeout_multiplier = send_map ? FIRST_INIT_TIMEOUT_MULTIPLIER : 1.0;
    data_stream data = read_player(bot_name, status, timeout_multiplier);

    if(status != runner::Status::Ok){
        cerr << "Player " << bot_name << " died during init" << endl;
        return unexpected(1);
    }
    unsigned bot_class_id;
    if(!(data >> bot_class_id)){
        cerr << "Error in reading bot_class_id from player " << bot_name << endl;
        return unexpected(1);
    }
    return bot_class_id;
}

Turn parse_turn(data_stream &data){
    Turn ret;
    string line;
    while(getline(data, line)){
        data_stream ss(line);
        string type;
        ss >> type;
        if(type == "MOVE"){
            if(ret.move.has_value())
                continue;
            int x, y;
            if (ss >> x >> y) {
                ret.move = {x,y};
            }
        }
        if(type == "SHOOT"){
            if(ret.shoot.has_value())
                continue;
            int x, y;
            if (ss >> x >> y) {
                ret.shoot = {x,y};
            }
        }
        if(type == "PING"){
            if(ret.ping.has_value())
                continue;
            int x, y;
            unsigned value;
            if (ss >> x >> y >> value) {
                ret.ping = {x,y,value};
            }
        }
#ifdef ENABLE_DEBUG_DRAW
        if(type == "DEBUG_DOT"){
            float x, y;
            if (ss >> x >> y && std::isfinite(x) && std::isfinite(y)) {
                uint32_t color = parse_debug_color(ss);
                ret.debug_dots.push_back({x, y, color});
            }
        }
        if(type == "DEBUG_LINE"){
            float x1, y1, x2, y2;
            if (ss >> x1 >> y1 >> x2 >> y2 &&
                std::isfinite(x1) && std::isfinite(y1) &&
                std::isfinite(x2) && std::isfinite(y2)) {
                uint32_t color = parse_debug_color(ss);
                ret.debug_lines.push_back({x1, y1, x2, y2, color});
            }
        }
#endif
    }
    return ret;
}

expected<Turn, unsigned> Runner::get_bot_turn(const Bot* bot, const Map& map,
        const vector<Bot*>& bots, const vector<Bullet*> &bullets, const vector<Ping>
        &pings, const vector<Zone>& zones, unsigned turn_num) {
    string bot_name = bot->get_bot_name();
    data_stream payload, log;
    runner::Status status;
    log << "[STARTING TURN " << turn_num << "]";

    payload << "TURN " << turn_num << "\n";
    // My bot info
    payload << client::marshall_my_bot(bot);

    // Visible points
    /* Netreba to posielat
    vector<Point> _visible_points = bot->get_visible(map), visible_points;
    for(auto p : _visible_points)
        if(map.is_inside(p)) visible_points.push_back(p);

    payload << client::marshall_visible_points(visible_points);
    */

    // Visible bots
    payload << client::marshall_visible_bots(bots);

    // Visible bullets
    payload << client::marshall_visible_bullets(bullets);

    // Teammate pings
    payload << client::marshall_pings(pings);

    ScopedResume guard(*this, bot_name);

    runner::sendCommand("TO PLAYER" , {bot_name, log.str()}, payload.str());
    runner::read(status);

    if(status != runner::Status::Ok){
        cerr << "Runner could not send data to " << bot_name << endl;
        return unexpected(1);
    }


    data_stream data = read_player(bot_name, status);

    if(status != runner::Status::Ok){
        cerr << "Error in reading response from player " << bot_name << endl;
        return unexpected(1);
    }

    return parse_turn(data);
}

void Runner::init_observer(const Map& map, const vector<Zone>& zones, const vector<Bot*> &bots){
    data_stream payload;
    runner::Status status;

    // Construct payload
    payload << "{";

    // Turn number
    payload << "\"turn\":0" << ",";

    // Map info
    payload << "\"map\":" << observer::marshall_map(map) << ",";

    // Players info
    payload << "\"bots\":" << observer::marshall_bots(bots) << ",";

    // Bullets info
    payload << "\"bullets\":null" << ",";

    // Pings info
    payload << "\"pings\":null" << ",";

    // Zones
    payload << "\"zones\":" << observer::marshall_zones(zones) << ",";

    // Scores
    payload << "\"scores\":null";

    payload << "}\n";

    runner::sendCommand("TO OBSERVER", payload.str());
    runner::read(status);

    if(status != runner::Status::Ok){
        cerr << "Could not send data to observer" << endl;
    }
}

#ifdef ENABLE_DEBUG_DRAW
void Runner::send_turn_to_observer(const Map& mapa, const vector<Bot*> &bots,
    const set<Bullet*> &bullets, const vector<Ping> &pings, const map<string, int>& scores,
    const vector<DebugDraw> &debug_draws, unsigned turn_num){
#else
void Runner::send_turn_to_observer(const Map& mapa, const vector<Bot*> &bots,
    const set<Bullet*> &bullets, const vector<Ping> &pings, const map<string, int>& scores, unsigned turn_num){
#endif
    data_stream payload;
    runner::Status status;

    // Construct payload
    payload << "{";

    // Turn number
    payload << "\"turn\":" << turn_num << ",";

    // Map info
    payload << "\"map\":null" << ",";

    // Players info
    payload << "\"bots\":" << observer::marshall_bots(bots) << ",";

    // Bullets info
    payload << "\"bullets\":" << observer::marshall_bullets(bullets) << ",";

    // Pings info
    payload << "\"pings\":" << observer::marshall_pings(pings) << ",";

    // Scores
    payload << "\"players\":" << observer::marshall_scores(scores);

#ifdef ENABLE_DEBUG_DRAW
    // Local debug draw primitives
    payload << ",\"debug_draw\":" << observer::marshall_debug_draws(debug_draws);
#endif

    payload << "}\n";

    runner::sendCommand("TO OBSERVER", payload.str());
    runner::read(status);

    if(status != runner::Status::Ok){
        cerr << "Could not send data to observer" << endl;
    }
}

void Runner::send_scores(const map<string, int>& scores){
    data_stream payload;
    runner::Status status;

    for(auto it = scores.begin();it != scores.end();it++){
        if(it != scores.begin())
            payload << "\n";
        payload << it->first<< " " << it->second;
    }

    runner::sendCommand("SCORES", payload.str());
    runner::read(status);

    if(status != runner::Status::Ok){
        cerr << "Could not send scores to runner" << endl;
    }
}
