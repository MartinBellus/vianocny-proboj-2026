#pragma once
#include <expected>
#include <string>
#include <vector>

#include "bot_positions.h"
#include "bullet.h"
#include "helper_classes.h"
#include "map.h"
#include "point.h"

class Bot {
   public:
    /// @brief Constructor
    /// @param name
    /// @param owner_id short owner_id
    /// @param position position

    Bot(const std::string& name, const BotID bot_id,
        const PlayerID owner_id);

    /// @brief Try to move the bot to the given position.
    /// @param position target position
    /// @param map current map
    /// @return New position if the move is successful, otherwise the error code
    /// (1 - too far, 2 - blocked by wall, 3 - blocked by bot)
    virtual std::expected<const Point, unsigned> move(const Point, const Map&,
                                                      BotPositions&);

    /// @brief Just change the bots position - don't check requirements for move turn (still check if the spot is free)
    /// @param position target position
    /// @param map current map
    /// @return New position if the move is successful, otherwise the error code
    /// (1 - too far, 2 - blocked by wall, 3 - blocked by bot)
    virtual std::expected<const Point, unsigned> change_position(const Point, const Map&, BotPositions&);

    /// @brief Try to shoot at the given position.
    /// @param position position to shoot at
    /// @return Bullet if the shoot is successful, otherwise the error code (1 -
    /// cooldown, 2 - shooting at own position)
    virtual std::expected<Bullet*, unsigned> shoot(const Point) = 0;
    /// @brief Get the visible points from the bot's position.
    /// @param map current map
    /// @return Vector of visible points
    virtual std::vector<Point> get_visible(const Map&) const;

    /// @brief Process the bot taking damage from a bullet.
    /// @param bullet bullet
    virtual void take_damage(Bullet*);

    /// @brief Get the bot's width.
    unsigned short get_width() const { return width; }

    /// @brief Get the bot's length.
    unsigned short get_length() const { return length; }

    /// @brief Get the bot owner's ID.
    PlayerID get_owner_id() const { return owner_id; }

    /// @brief Get the bot's name.
    std::string get_bot_name() const { return name; }

    /// @brief Get bots position.
    Point get_position() const { return position; }

    /// @brief Get the bot's health.
    int get_health() const { return hp; }

    /// @brief Get the bot's vision range.
    unsigned short get_vision_range() const { return vision_range; }

    /// @brief Get the bot's shoot cooldown remaining.
    unsigned short get_shoot_cooldown_remaining() const {
        return shoot_cooldown_remaining;
    }

    /// @brief Check if the bot is alive.
    virtual bool is_alive() const { return hp > 0; }

    /// @brief Get the bot's class.
    virtual std::string get_class() const = 0;

    /// @brief Get the bot's class id.
    virtual unsigned short get_class_id() const = 0;

    /// @brief Destructor
    virtual ~Bot() = default;

    /// @brief Called every turn
    virtual void tick() {
        if (shoot_cooldown_remaining > 0) {
            shoot_cooldown_remaining--;
        }
    }
    
    /// @brief get the bot's owner
    PlayerID get_owner() const { return owner_id; }

    BotID get_bot_id() const {return bot_id;}

    /// @brief get list of bots visible by this bot
    /// @return set of PlayerIDs of visible bots
    std::set<BotID> get_visible_bots(const Map& map, const BotPositions& bot_positions);

    /// @brief get list of bullets visible by bot
    /// @return set of pointers to visible bullets
    std::vector<Bullet*> get_visible_bullets(const Map& map, const std::set<Bullet*>& bullets);
    
    /// @brief Called on death, clear the bot from the map
    void die(BotPositions& bot_positions);

    void kill() { hp = 0;}


   protected:
    const std::string name;
    const BotID bot_id;
    int hp;
    const PlayerID owner_id;
    Point position;
    unsigned short width;
    unsigned short length;
    unsigned short vision_range;
    unsigned short shoot_cooldown_remaining;
    int max_hp;
    bool is_placed = false;
    
    Point get_left_top(Point center) const { return center - Point(width / 2, length / 2); }
    Point get_right_bottom(Point center) const { return center + Point((width - 1) / 2, (length - 1) / 2); }
    Point get_left_top() const { return get_left_top(position); }
    Point get_right_bottom() const { return get_right_bottom(position); }
    std::vector<Point> get_in_vision_range() const;
};