#pragma once

#include "bot.h"

class ShooterBot : public Bot{
public:
    std::expected<Bullet*, unsigned> shoot(const Point) override;
    std::string get_class() const override { return "ShooterBot"; }
    unsigned short get_class_id() const override { return 1; }
    static std::expected<Bot*,std::vector<BotID>> make(const std::string& name, const BotID bot_id,
               const PlayerID owner_id, const Point position, const Map& map, BotPositions& bot_positions);

private:
    ShooterBot(const std::string& name, const BotID bot_id,
               const PlayerID owner_id);
};
