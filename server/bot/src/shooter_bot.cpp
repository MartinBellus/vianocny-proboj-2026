
#include "shooter_bot.h"

#include "basic_bullet.h"

namespace ShooterBotStats {
constexpr unsigned short WIDTH = 3;
constexpr unsigned short LENGHT = 3;
constexpr unsigned short VISION_RANGE = 25;
constexpr unsigned short HP = 15;
constexpr unsigned short SHOOT_COOLDOWN = 5;
constexpr unsigned short BULLET_SPEED = 7;
constexpr float BULLET_DAMAGE = 4;
constexpr unsigned BULLET_LIFETIME = 7;
}  // namespace ShooterBotStats

std::expected<Bot*, std::vector<BotID>> ShooterBot::make(
    const std::string& name, const BotID bot_id, const PlayerID owner_id,
    const Point position, const Map& map, BotPositions& bot_positions) {
    ShooterBot* res = new ShooterBot(name, bot_id, owner_id);

    auto ret = res->change_position(position, map, bot_positions);

    if (!ret.has_value()) {
        // i know incredibly ugly
        std::vector<BotID> err;
        if (ret.error() == 2) {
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

ShooterBot::ShooterBot(const std::string& name, const BotID bot_id,
                       const PlayerID owner_id)
    : Bot(name, bot_id, owner_id) {
    width = ShooterBotStats::WIDTH;
    length = ShooterBotStats::LENGHT;
    vision_range = ShooterBotStats::VISION_RANGE;
    hp = ShooterBotStats::HP;
    shoot_cooldown_remaining = ShooterBotStats::SHOOT_COOLDOWN;
    max_hp = ShooterBotStats::HP;
}

std::expected<Bullet*, unsigned> ShooterBot::shoot(
    const Point target_position) {
    if (target_position == position) {
        return std::unexpected(2);
    }
    if (shoot_cooldown_remaining > 0) {
        return std::unexpected(1);
    }
    shoot_cooldown_remaining = ShooterBotStats::SHOOT_COOLDOWN;

    Bullet* bullet = new BasicBullet(
        position, target_position, ShooterBotStats::BULLET_DAMAGE, owner_id,
        bot_id, ShooterBotStats::BULLET_SPEED, ShooterBotStats::BULLET_LIFETIME);
    return bullet;
}