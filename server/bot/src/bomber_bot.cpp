
#include "bomber_bot.h"
#include "bomb_bullet.h"

namespace BomberBotStats {
    constexpr unsigned short WIDTH = 3;
    constexpr unsigned short LENGHT = 3;
    constexpr unsigned short VISION_RANGE = 30;
    constexpr unsigned short HP = 10;
    constexpr unsigned short SHOOT_COOLDOWN = 8;
    constexpr unsigned short BULLET_SPEED = 5;
    constexpr float BULLET_DAMAGE = 0;
    constexpr unsigned BULLET_LIFETIME = 3;
}

std::expected<Bot *, std::vector<BotID>> BomberBot::make(const std::string &name, const BotID bot_id, const PlayerID owner_id,
    const Point position, const Map& map, BotPositions &bot_positions) {
    BomberBot* res = new BomberBot(name, bot_id, owner_id);

    auto ret = res->change_position(position, map, bot_positions);

    if(!ret.has_value()) {
        // i know incredibly ugly
        std::vector<BotID> err;
        if(ret.error() == 2) {
            delete res;
            return std::unexpected(err);
        }
        const Point new_left_top = res->get_left_top(position);
        const Point new_right_bottom = res->get_right_bottom(position);

        // Check if the new position is blocked by walls or other bots
        for (Point pos : points_in_rectangle(new_left_top, new_right_bottom)) {
            auto content = bot_positions.get_bot(pos);
            if (content.has_value() && content.value() != bot_id)
                err.push_back(content.value());
        }

        delete res;
        return std::unexpected(err);
    }

    return (Bot*)res;
}

BomberBot::BomberBot(const std::string& name, const BotID bot_id,
                       const PlayerID owner_id)
    : Bot(name, bot_id, owner_id) {
        
    width = BomberBotStats::WIDTH;
    length = BomberBotStats::LENGHT;
    vision_range = BomberBotStats::VISION_RANGE;
    hp = BomberBotStats::HP;
    shoot_cooldown_remaining = BomberBotStats::SHOOT_COOLDOWN;
    max_hp = BomberBotStats::HP;
    }

std::expected<Bullet*, unsigned> BomberBot::shoot(const Point target_position) {
    if (target_position == position) {
        return std::unexpected(2);
    }
    if (shoot_cooldown_remaining > 0) {
        return std::unexpected(1);
    }
    shoot_cooldown_remaining = BomberBotStats::SHOOT_COOLDOWN;
    
    Bullet* bullet = new BombBullet(position, target_position, BomberBotStats::BULLET_DAMAGE, owner_id, bot_id, BomberBotStats::BULLET_SPEED, BomberBotStats::BULLET_LIFETIME);
    return bullet;
}