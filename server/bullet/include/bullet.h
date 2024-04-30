#pragma once

#include <set>
#include <vector>
#include <functional>

#include "bot_positions.h"
#include "helper_classes.h"
#include "map.h"
#include "point.h"
#include "vec2d.h"

/// @brief Class describing a flying bullet
class Bullet {
   public:
    /// @brief Constructor
    /// @param source Source position
    /// @param target Target position
    /// @param damage Damage
    /// @param owner_id Owner id
    /// @param speed speed
    Bullet(const Point& source, const Point& target, float damage,
           PlayerID owner_id, BotID bot_id, float speed, unsigned lifetime);

    /// @brief Do a step of the bullet
    /// @return hit bots ordered from the closest
    virtual std::vector<BotID> tick(Map&, BotPositions&);

    /// @brief Get the bullet's damage
    float get_damage() const { return damage; }

    /// @brief Get id of the bot that fired the bullet
    BotID get_bot_id() const { return bot_id; }

    /// @brief Get the bullet's owner id
    PlayerID get_owner_id() const { return owner_id; };

    /// @brief Get tile coordinates that the bullet is currently on
    /// @return tile coordinates
    Vec2D get_position() const { return position;}

    /// @brief Get direction of bullet
    /// @return Point (dx, dy) in reduced form
    Point get_reduced_direction() const;

    /// @brief Get direction of the bullet
    /// @return Direction with magnitude equal to speed
    Vec2D get_direction() const { return direction; }

    /// @brief Get number of tiles the bullet travels in one tick
    float get_speed() const { return speed; }

    /// @brief Get number of remaining turns the bullet will fly
    float get_lifetime() const { return remaining_turns; }
    
    /// @brief Check whether the bullet is still flying
    virtual bool is_alive() const { return alive; }

    /// @brief Get type of bullet
    virtual int get_type() const = 0;

    /// @brief Destructor
    virtual ~Bullet() = 0;

    /// @brief Get the square the bullet belongs to (for visibility purposes)
    Point get_square() const {
        return {(int)round(position.x), (int)round(position.y)};
    }

    /// @brief Get coordinates of point, when bullet first enters Point p
    /// @param point usually wall or blocking point
    Vec2D project(Point) const;

    /// @brief Get the target of the bullet
    Point get_target() const {
        return target;
    }

    BulletID get_id() const {
        return bullet_id;
    }

   protected:
       /// @brief Find all squares, that the bullet passes through after one tick
       /// @param isBlocked function, that tells, if Point p blocked
       /// @return Vector of points, that the bullet passes through in correct order
       std::vector<Point> get_hit_squares(std::function<bool(const Point &)> = [](const Point &p) { return false;});

       Vec2D position;
       Vec2D direction;

       float damage;
       const PlayerID owner_id;
       const BotID bot_id;
       float speed;
       const Point source;
       const Point target;
       std::set<BotID> ignored_bots; // owning bot and bots that were already hit
       const BulletID bullet_id;
        unsigned remaining_turns;
       bool alive;

       static unsigned id_counter;
};
