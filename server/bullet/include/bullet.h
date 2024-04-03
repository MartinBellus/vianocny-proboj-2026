#pragma once

#include <set>
#include <vector>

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
           PlayerID owner_id, BotID bot_id, float speed);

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

    /// @brief Get real position of the bullet using orthogonal projection on direction line
    /// @return position
    Vec2D get_real_position() const;

    /// @brief Get direction of the bullet
    /// @return Direction with magnitude equal to speed
    Vec2D get_direction() const { return direction; }
    
    /// @brief Check whether the bullet is still flying
    virtual bool is_alive() const { return remaining_range > 0; }

    /// @brief Destructor
    virtual ~Bullet() = 0;

    /// @brief Get the square the bullet belongs to (for visibility purposes)
    Point get_square() const {
        return {(int)round(position.x), (int)round(position.y)};
    }

    BulletID get_id() const {
        return bullet_id;
    }

   private:
    Vec2D position;
    Vec2D direction;
    // TODO add bullet id

    float damage;
    const PlayerID owner_id;
    const BotID bot_id;
    float speed;
    float remaining_range;
    const Point source;
    const Point target;
    std::set<BotID> ignored_bots; // owning bot and bots that were already hit
    const BulletID bullet_id;

    static unsigned id_counter;
};
