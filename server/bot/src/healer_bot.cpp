
#include "healer_bot.h"
#include "basic_bullet.h"

namespace HealerBotStats {
    constexpr unsigned short WIDTH = 3;
    constexpr unsigned short LENGHT = 3;
    constexpr unsigned short VISION_RANGE = 55;
    constexpr unsigned short HP = 20;
    constexpr unsigned short SHOOT_COOLDOWN = 2;
    constexpr unsigned short BULLET_SPEED = 10;
    constexpr float BULLET_DAMAGE = -1;
    constexpr unsigned BULLET_LIFETIME = 3;
}

std::expected<Bot *, std::vector<BotID>> HealerBot::make(const std::string &name, const BotID bot_id, const PlayerID owner_id,
    const Point position, const Map& map, BotPositions &bot_positions) {
    HealerBot* res = new HealerBot(name, bot_id, owner_id);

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

HealerBot::HealerBot(const std::string& name, const BotID bot_id,
                       const PlayerID owner_id)
    : Bot(name, bot_id, owner_id) {
        
    width = HealerBotStats::WIDTH;
    length = HealerBotStats::LENGHT;
    vision_range = HealerBotStats::VISION_RANGE;
    hp = HealerBotStats::HP;
    shoot_cooldown_remaining = HealerBotStats::SHOOT_COOLDOWN;
    max_hp = HealerBotStats::HP;
    }

std::expected<Bullet*, unsigned> HealerBot::shoot(const Point target_position) {
    if (target_position == position) {
        return std::unexpected(2);
    }
    if (shoot_cooldown_remaining > 0) {
        return std::unexpected(1);
    }
    shoot_cooldown_remaining = HealerBotStats::SHOOT_COOLDOWN;
    
    Bullet* bullet = new BasicBullet(position, target_position, HealerBotStats::BULLET_DAMAGE, owner_id, bot_id, HealerBotStats::BULLET_SPEED, HealerBotStats::BULLET_LIFETIME);
    return bullet;
}