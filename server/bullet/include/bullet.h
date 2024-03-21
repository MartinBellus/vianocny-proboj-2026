#pragma once
#include <set>
#include <vector>
#include "point.h"
#include "helper_classes.h"

/// @brief Class describing a flying bullet
class Bullet{
public:
    /// @brief Constructor
    /// @param source Source position
    /// @param target Target position
    /// @param damage Damage
    /// @param owner_id Owner id
    /// @param speed speed
    Bullet(const Point& source, const Point& target, unsigned short damage, unsigned short owner_id, float speed)
        : source(source), target(target), damage(damage), owner_id(owner_id), speed(speed) {}
    
    // TODO not implemented
    /// @brief Do a step of the bullet
    /// @return hit bots ordered from the closest
    std::vector<BotID> tick(Map&);

    /// @brief Get the bullet's damage
    unsigned get_damage() const {return damage;}

    /// @brief Get the bullet's owner id
    PlayerID get_owner_id() const {return owner_id;};

    friend bool operator<(const Bullet& lhs, const Bullet& rhs) {return lhs.source < rhs.source;};

private:
    float x;
    float y;
    unsigned damage;
    const PlayerID owner_id;
    float speed;
    float remaining_range;
    const Point source;
    const Point target;
    std::set<BotID> already_hit_players;
};