#pragma once

#include "bot.h"

class ShooterBot : public Bot{
public:
    ShooterBot(const std::string& name, const unsigned bot_id,
               const unsigned short owner_id, const Point position);

    std::expected<Bullet*, unsigned> shoot(const Point) override;
    std::string get_class() const override { return "ShooterBot"; }
private:
};
