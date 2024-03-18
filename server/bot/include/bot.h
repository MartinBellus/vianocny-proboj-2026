#pragma once
#include "point.h"
#include "map.h"
#include "bullet.h"
#include "marching.h"
#include <expected>
#include <string>

class Bot{
public:
    /// @brief Constructor
    /// @param string name
    /// @param unsigned short owner_id
    /// @param Point position

    Bot(const std::string& name, const unsigned bot_id, const unsigned short owner_id, const Point& position)
        : name(name), bot_id(bot_id) owner_id(owner_id), position(position) {}

    /// @brief Try to move the bot to the given position.
    /// @param Point position
    /// @param Map current map
    /// @return New position if the move is successful, otherwise the error code
    virtual std::expected<const Point, unsigned> move(const Point&, const Map&);
    
    /// @brief Try to shoot at the given position.
    /// @param Point position to shoot at
    /// @return Bullet if the shoot is successful, otherwise the error code
    virtual std::expected<const Bullet, unsigned> shoot(const Point&) = 0;
    
    /// @brief Get the visible points from the bot's position.
    /// @param Map current map
    /// @return Vector of visible points
    virtual vector<Point> get_visible(const Map&) const;
    
    /// @brief Process the bot taking damage from a bullet.
    /// @param Bullet bullet
    virtual void take_damage(const Bullet&) = 0;
    
    /// @brief Get the bot's width.
    unsigned short get_width() const {return width;}
    
    /// @brief Get the bot's length.
    unsigned short get_length() const {return length;}
    
    /// @brief Get the bot's position.
    unsigned short get_owner_id() const {return owner_id;}
    
    /// @brief Check if the bot is alive.
    virtual bool is_alive() const {return hp > 0;}
protected:
    const std::string name;
    const unsigned bot_id;
    unsigned hp;
    const unsigned short owner_id;
    Point position;
    unsigned short width;
    unsigned short length;
    unsigned short vision_range;
};