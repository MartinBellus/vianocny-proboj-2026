
#include "shooter_bot.h"
#include "basic_bullet.h"

namespace ShooterBotStats {
    constexpr unsigned short WIDTH = 3;
    constexpr unsigned short LENGHT = 3;
    constexpr unsigned short VISION_RANGE = 15;
    constexpr unsigned short HP = 100;
    constexpr unsigned short SHOOT_COOLDOWN = 3;
    constexpr unsigned short BULLET_SPEED = 4;
    constexpr float BULLET_DAMAGE = 25;
    constexpr unsigned BULLET_LIFETIME = 5;
}

std::expected<Bot *, std::vector<BotID>> ShooterBot::make(const std::string &name, const BotID bot_id, const PlayerID owner_id,
    const Point position, const Map& map, BotPositions &bot_positions) {
    ShooterBot* res = new ShooterBot(name, bot_id, owner_id);

    auto ret = res->change_position(position, map, bot_positions);

    if(!ret.has_value()) {
        // i know incredibly ugly
        std::vector<BotID> err;
        if(ret.error() == 2) return std::unexpected(err);
        const Point new_left_top = res->get_left_top(position);
        const Point new_right_bottom = res->get_right_bottom(position);

        // Check if the new position is blocked by walls or other bots
        for (int x = new_left_top.x; x <= new_right_bottom.x; x++) {
            for (int y = new_left_top.y; y <= new_right_bottom.y; y++) {
                auto content = bot_positions.get_bot(Point(x, y));
                if (content.has_value() && content.value() != bot_id)
                    err.push_back(content.value());
            }
        }

        return std::unexpected(err);
    }

    return (Bot*)res;
}

ShooterBot::ShooterBot(const std::string& name, const BotID bot_id,
                       const PlayerID owner_id)
    : Bot(name, bot_id, owner_id) {
        
    width = ShooterBotStats::WIDTH;
    length = ShooterBotStats::LENGHT;
    vision_range = ShooterBotStats::VISION_RANGE;
    hp = ShooterBotStats::HP;
    shoot_cooldown_remaining = ShooterBotStats::SHOOT_COOLDOWN;
    }

std::expected<Bullet*, unsigned> ShooterBot::shoot(const Point target_position) {
    if (target_position == position) {
        return std::unexpected(2);
    }
    if (shoot_cooldown_remaining > 0) {
        return std::unexpected(1);
    }
    shoot_cooldown_remaining = ShooterBotStats::SHOOT_COOLDOWN;
    
    Bullet* bullet = new BasicBullet(position, target_position, ShooterBotStats::BULLET_DAMAGE, owner_id, bot_id, ShooterBotStats::BULLET_SPEED, ShooterBotStats::BULLET_LIFETIME);
    return bullet;
}