
#include "shooter_bot.h"
#include "basic_bullet.h"

constexpr unsigned short SHOOTER_BOT_WIDTH = 3;
constexpr unsigned short SHOOTER_BOT_LENGHT = 3;
constexpr unsigned short SHOOTER_BOT_VISION_RANGE = 15;
constexpr unsigned short SHOOTER_BOT_HP = 100;
constexpr unsigned short SHOOTER_BOT_SHOOT_COOLDOWN = 3;
constexpr unsigned short SHOOTER_BOT_BULLET_SPEED = 4;
constexpr float SHOOTER_BOT_DAMAGE = 25;

std::expected<Bot *, unsigned> ShooterBot::make(const std::string &name, const BotID bot_id, const PlayerID owner_id,
    const Point position, const Map& map, BotPositions &bot_positions) {
    Bot* res = new ShooterBot(name, bot_id, owner_id);

    auto ret = res->change_position(position, map, bot_positions);

    if(!ret.has_value()) return std::unexpected(ret.error());

    return res;
}

ShooterBot::ShooterBot(const std::string& name, const BotID bot_id,
                       const PlayerID owner_id)
    : Bot(name, bot_id, owner_id) {
        
    width = SHOOTER_BOT_WIDTH;
    length = SHOOTER_BOT_LENGHT;
    vision_range = SHOOTER_BOT_VISION_RANGE;
    hp = SHOOTER_BOT_HP;
    shoot_cooldown_remaining = SHOOTER_BOT_SHOOT_COOLDOWN;
    }

std::expected<Bullet*, unsigned> ShooterBot::shoot(const Point target_position) {
    if (target_position == position) {
        return std::unexpected(2);
    }
    if (shoot_cooldown_remaining > 0) {
        return std::unexpected(1);
    }
    shoot_cooldown_remaining = SHOOTER_BOT_SHOOT_COOLDOWN;
    
    Bullet* bullet = new BasicBullet(position, target_position, SHOOTER_BOT_DAMAGE, owner_id, bot_id, SHOOTER_BOT_BULLET_SPEED);
    return bullet;
}