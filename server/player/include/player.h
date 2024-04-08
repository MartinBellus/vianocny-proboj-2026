#pragma once

#include "helper_classes.h"
#include "ping.h"

class Player{
    PlayerID id;
    int score;
    std::string name;
    std::vector<Ping> pings;
    
    std::vector<Ping> next_pings;

public:
    Player(const PlayerID id, const std::string& name) : id(id), name(name), score(0) {}
    Player() = default;

    PlayerID get_id() const { return id; }
    int get_score() const { return score; }
    std::string get_name() const { return name; }

    void set_score(const int new_score) { score = new_score; }
    void add_score(const int new_score) { score += new_score; }
    // TODO might want to return next_pings depending on move order
    std::vector<Ping> get_pings() { return pings; }
    
    void add_ping(Point position, unsigned value, BotID bot){
        next_pings.push_back(Ping(position, value, id, bot));
    }
    
    void update_pings(){
        pings = next_pings;
        next_pings.clear();
    }
};