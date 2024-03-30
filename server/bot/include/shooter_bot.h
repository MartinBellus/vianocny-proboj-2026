#pragma once

#include "bot.h"

class ShooterBot : public Bot{
public:
    ShooterBot(const std::string& name, const BotID bot_id,
               const PlayerID owner_id, const Point position, BotPositions& bot_positions);

    std::expected<Bullet*, unsigned> shoot(const Point) override;
    std::string get_class() const override { return "ShooterBot"; }
    // TODO rozumne rozdelit id jednotlivym classam
    unsigned short get_class_id() const override { return 1; }
private:
};
