#pragma once

#include "bot.h"

class MinerBot : public Bot{
public:
    std::expected<Bullet*, unsigned> shoot(const Point) override;
    std::string get_class() const override { return "MinerBot"; }
    unsigned short get_class_id() const override { return 4; }
    static std::expected<Bot*,std::vector<BotID>> make(const std::string& name, const BotID bot_id,
               const PlayerID owner_id, const Point position, const Map& map, BotPositions& bot_positions);

private:
    MinerBot(const std::string& name, const BotID bot_id,
               const PlayerID owner_id);
};
