#pragma once

#include "bullet.h"

class BasicBullet : public Bullet {
   public:
    BasicBullet(const Point& source, const Point& target, float damage,
                PlayerID owner_id, BotID bot_id, float speed, unsigned lifetime)
        : Bullet(source, target, damage, owner_id, bot_id, speed, lifetime){};

    // TODO priradit type bulletkam
    int get_type() const override { return 1; }
    ~BasicBullet() override = default;
};