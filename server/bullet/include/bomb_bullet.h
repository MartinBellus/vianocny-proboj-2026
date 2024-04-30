#pragma once

#include "bullet.h"

class BombBullet : public Bullet {
   public:
    BombBullet(const Point& source, const Point& target, float damage,
                PlayerID owner_id, BotID bot_id, float speed, unsigned lifetime)
        : Bullet(source, target, damage, owner_id, bot_id, speed, lifetime){};

    int get_type() const override { return 2; }
    ~BombBullet() override = default;
    virtual std::vector<BotID> tick(Map& map, BotPositions& bot_positions) override;
};