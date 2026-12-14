#pragma once

#include <cmath>
#include <compare>
#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#include "point.h"
#include "vec2d.h"

typedef unsigned short us;

enum class TileType : unsigned { EMPTY, WALL, WATER, BUSH, SPAWN, ZONE, MAX };

/// @brief Get properties of given tile
const std::map<TileType, int> tile_properties = {
    {TileType::EMPTY, 0b0000}, {TileType::WALL, 0b0111},
    {TileType::WATER, 0b0010}, {TileType::BUSH, 0b1000},
    {TileType::SPAWN, 0b0000}, {TileType::ZONE, 0b0000}};

/// @brief Defines property constants
namespace Properties {
const unsigned BLOCKS_VISION = 0b0001;
const unsigned BLOCKS_MOVEMENT = 0b0010;
const unsigned BLOCKS_BULLETS = 0b0100;
const unsigned CONCEALS_BOTS = 0b1000;
}  // namespace Properties

enum class BotClass : unsigned {
    ShooterBot = 1,
    HealerBot = 2,
    BomberBot = 3,
    MinerBot = 4,
    PLACEHOLDER4,
    MAX
};

/// @brief struct reprezentujuci hernu map
/// @param width sirka mapy
/// @param height vyska mapy
/// @param fields 2d vector, v ktorom su ulozene policka mapy
struct Map {
    int width = 0;
    int height = 0;
    std::vector<std::vector<TileType>> fields;

    Map(int width, int height, std::vector<std::vector<TileType>> fields)
        : width(width), height(height), fields(fields) {}

    Map() {}

    /// @brief zisti, ci je bod position v mape
    /// @param position bod
    /// @param width sirka mapy
    /// @param height vyska mapy
    /// @return vrati true, ked je bod v mape
    bool is_inside(const Point& p) const {
        return p.x >= 0 && p.x < width && p.y >= 0 && p.y < height;
    }

    TileType get_field(const Point& position) const {
        if (!is_inside(position)) {
            std::cerr << "Point out of map\n";
            exit(1);
        }
        return fields[position.y][position.x];
    }

    bool blocks_bullets(const Point& pos) const {
        return !is_inside(pos) || (tile_properties.at(get_field(pos)) &
                                   Properties::BLOCKS_BULLETS);
    }

    bool conceals_bots(const Point& pos) const {
        return !is_inside(pos) ||
               (tile_properties.at(get_field(pos)) & Properties::CONCEALS_BOTS);
    }

    bool blocks_vision(const Point& pos) const {
        return !is_inside(pos) ||
               (tile_properties.at(get_field(pos)) & Properties::BLOCKS_VISION);
    }

    bool blocks_movement(const Point& pos) const {
        return !is_inside(pos) || (tile_properties.at(get_field(pos)) &
                                   Properties::BLOCKS_MOVEMENT);
    }

    bool is_walkable(const Point& position, int bot_width,
                     int bot_length) const {
        Point left_top = position - Point(bot_width / 2, bot_length / 2);
        Point right_bottom = position + Point(bot_width / 2, bot_length / 2);

        if (!is_inside(left_top) || !is_inside(right_bottom)) return false;

        for (int x = left_top.x; x <= right_bottom.x; x++) {
            for (int y = left_top.y; y <= right_bottom.y; y++) {
                if (blocks_movement(Point(x, y))) return false;
            }
        }
        return true;
    }
};

/// @brief struct reprezentujuci statistiky bota
/// @param width sirka bota
/// @param height vyska bota
/// @param vision_range viditelny rozsah bota
/// @param max_hp maximalne zivoty bota
/// @param shoot_cooldown cas do dalsieho mozneho vystrelu
/// @param bullet_speed rychlost strely
/// @param bullet_damage damage strely
/// @param bullet_ttl zivotnost strely
/// @param respawn_time cas do respawnutia bota
/// @param bush_vision_range viditelny rozsah bota v krizoch
struct BotClassStats {
    int width;
    int height;
    int vision_range;
    int max_hp;
    int shoot_cooldown;
    float bullet_speed;
    float bullet_damage;
    int bullet_ttl;
    int respawn_time;
    int bush_vision_range;
};

/// @brief struct reprezentujuci bota, za ktoreho tahas
/// @param bot_class botova classa
/// @param stats statistiky bota
/// @param team_id ID tymu, b ktorom dany bot je
/// @param position momentalna pozicia bota
/// @param hp zivoty bota
/// @param shoot_cooldown cas do dalsieho mozneho vystrelu
struct MyBot {
    BotClass bot_class;
    BotClassStats stats;
    int team_id;
    Point position;
    int hp;
    int shoot_cooldown;

    MyBot(BotClass bot_class, int team_id, Point position, int hp,
          int shoot_cooldown)
        : bot_class(bot_class),
          team_id(team_id),
          position(position),
          hp(hp),
          shoot_cooldown(shoot_cooldown) {}

    MyBot() {}
};

/// @brief struct reprezentujuci zvyznych botov na mape
/// @param position pozicia ineho bota
/// @param bot_class clasa ineho bota
/// @param team_id ID tymu ineho bota
struct OtherBot {
    Point position;
    BotClass bot_class;
    BotClassStats stats;
    int team_id;

    OtherBot(Point position, BotClass bot_class, int team_id)
        : position(position), bot_class(bot_class), team_id(team_id) {}

    OtherBot() {}
};

enum class BulletClass : unsigned {
    BasicBullet = 1,
    BombBullet = 2,
    PLACEHOLDE2,
    PLACEHOLDE3,
    PLACEHOLDE4,
    MAX
};

/// @brief struct reprezentujuci strely
/// @param position momentalna pozicia strely
/// @param direction bod, ku ktoremu strela leti
/// @param target
/// @param speed rychlost strely
/// @param ttl time to live
/// @param damage damage strely
/// @param bullet_class typ strely
/// @param team_id ID tymu, ktory vystrelil danu strelu
struct Bullet {
    Vec2D position;
    Vec2D direction;
    Point reduced_direction;
    Point target;
    float speed;
    int ttl;
    float damage;
    BulletClass bullet_class;
    int team_id;

    Bullet(Vec2D position, Point reduced_direction, Point target, float speed,
           int ttl, float damage, BulletClass bullet_class, int team_id)
        : position(position),
          reduced_direction(reduced_direction),
          target(target),
          speed(speed),
          ttl(ttl),
          damage(damage),
          bullet_class(bullet_class),
          team_id(team_id) {
        direction =
            Vec2D(reduced_direction.x, reduced_direction.y).normalize() * speed;
    }

    Bullet() {}

    // TODO add helper funkcions (get hit squares)
};

/// @brief struct reprezentujuci ping na mape
/// @param position pozicia pingu
/// @param value hodnota pingu
/// @param bot_id ID bota, ktory spravil ping
struct Ping {
    Point position;
    int value;
    int bot_id;

    Ping(Point position, int value, int bot_id)
        : position(position), value(value), bot_id(bot_id) {}

    Ping() {}
};

/// @brief struct reprezentujuci spawn point
/// @param position miesto spawn pointu na mape
/// @param team_id ID tymu, ktoremu prislucha dany spawn point
struct SpawnPoint {
    Point position;
    int team_id;

    SpawnPoint(Point position, int team_id)
        : position(position), team_id(team_id) {}

    SpawnPoint() {}
};

/// @brief struct reprezentujuci vsetky spawny daneho tymu
struct SpawnInfo {
    int bot_id;
    int team_id;
    std::vector<SpawnPoint> spawn_positions;

    SpawnInfo(int bot_id, int team_id, std::vector<SpawnPoint> spawn_positions)
        : bot_id(bot_id), team_id(team_id), spawn_positions(spawn_positions) {}

    SpawnInfo() {}
};

/// @brief zona, kde sa pripocitavaju body
/// @param center stred zony
/// @param radius polomer zony
/// @param score skore, ktore tmy dostane za to, ze zostane v zone
struct Zone {
    Point center;
    int radius;
    int score;

    Zone(Point center, int radius, int score)
        : center(center), radius(radius), score(score) {}

    Zone() {}
};

/// @brief struct reprezentujuci svet
struct World {
    Map map;
    MyBot my_bot;
    int my_bot_id;
    int my_team_id;
    std::vector<OtherBot> visible_bots;
    std::vector<Bullet> visible_bullets;
    std::vector<Ping> pings;
    std::vector<SpawnPoint> spawn_points;
    std::vector<Zone> zones;

    /// @brief Check if position is visible from `my_bot.position`
    /// @param position
    /// @return `true` if position is visible, `false` otherwise
    bool is_visible(const Point&) const;

    /// @brief Check if bot can move to given position, i.e. if it is not
    /// blocked by tile or other bot
    /// @param position
    /// @return `true` if bot can move to given position, `false` otherwise
    bool can_move_to(const Point& position) const {
        int my_width = my_bot.stats.width;
        int my_length = my_bot.stats.height;
        Point my_position = my_bot.position;

        if (!map.is_walkable(position, my_width, my_length)) return false;

        std::set<Point> blocked;

        for (auto bot : visible_bots) {
            if (bot.position == my_position) continue;

            BotClassStats stats = bot.stats;
            Point left_top =
                bot.position - Point(stats.width / 2, stats.height / 2);
            Point right_bottom =
                bot.position + Point(stats.width / 2, stats.height / 2);

            for (int x = left_top.x; x <= right_bottom.x; x++) {
                for (int y = left_top.y; y <= right_bottom.y; y++) {
                    blocked.insert(Point(x, y));
                }
            }
        }
        Point left_top = position - Point(my_width / 2, my_length / 2);
        Point right_bottom = position + Point(my_width / 2, my_length / 2);

        for (int x = left_top.x; x <= right_bottom.x; x++) {
            for (int y = left_top.y; y <= right_bottom.y; y++) {
                if (blocked.find(Point(x, y)) != blocked.end()) return false;
            }
        }
        return true;
    }

    World() {}
};

/// @brief pomocna struct na nacitanie initu
struct INIT {
    std::optional<Map> map;
    SpawnInfo spawn_info;
    std::vector<Zone> zones;

    INIT(Map map, SpawnInfo spawn_info, std::vector<Zone> zones)
        : map(std::move(map)),
          spawn_info(std::move(spawn_info)),
          zones(std::move(zones)) {}

    INIT() = default;
};

#ifdef ENABLE_DEBUG_DRAW
namespace proboj_detail {
void clear_debug_draws();
void flush_debug_draws();
void push_debug_dot(float x, float y, const std::string& color);
void push_debug_line(float x1, float y1, float x2, float y2,
                     const std::string& color);
}  // namespace proboj_detail

inline void debug_draw_dot(const Point& pos,
                           const std::string& color = "#ff0000") {
    proboj_detail::push_debug_dot(static_cast<float>(pos.x),
                                  static_cast<float>(pos.y), color);
}
inline void debug_draw_dot(const Vec2D& pos,
                           const std::string& color = "#ff0000") {
    proboj_detail::push_debug_dot(pos.x, pos.y, color);
}
inline void debug_draw_line(const Point& start, const Point& end,
                            const std::string& color = "#ff0000") {
    proboj_detail::push_debug_line(
        static_cast<float>(start.x), static_cast<float>(start.y),
        static_cast<float>(end.x), static_cast<float>(end.y), color);
}
inline void debug_draw_line(const Vec2D& start, const Vec2D& end,
                            const std::string& color = "#ff0000") {
    proboj_detail::push_debug_line(start.x, start.y, end.x, end.y, color);
}
#else
inline void debug_draw_dot(const Point&, const std::string& = "#ff0000") {}
inline void debug_draw_dot(const Vec2D&, const std::string& = "#ff0000") {}
inline void debug_draw_line(const Point&, const Point&,
                            const std::string& = "#ff0000") {}
inline void debug_draw_line(const Vec2D&, const Vec2D&,
                            const std::string& = "#ff0000") {}
#endif

/// @brief struct reprezentujuci tah pohybu
/// @param position miesto, kam sa chce hrac pohnut
struct MoveTurn {
    Point position;

    MoveTurn(Point position) : position(position) {}

    void print() { printf("MOVE %d %d\n", position.x, position.y); }
};

/// @brief struct reprezentujuci tah vystrelu
/// @param position miesto, kam chce hrac strielat
struct ShootTurn {
    Point position;

    ShootTurn(Point position) : position(position) {}

    void print() { printf("SHOOT %d %d\n", position.x, position.y); }
};

/// @brief struct reprezentujuci tah pingu
/// @param position pozicia pingu
/// @param value hodnota pingu
struct PingTurn {
    Point position;
    int value;

    PingTurn(Point position, int value) : position(position), value(value) {}

    void print() { printf("PING %d %d %d\n", position.x, position.y, value); }
};

/// @brief struct reprezentujuci tah
// TODO krajsi interface
struct Turn {
    std::optional<MoveTurn> move_turn = std::nullopt;
    std::optional<ShootTurn> shoot_turn = std::nullopt;
    std::optional<PingTurn> ping_turn = std::nullopt;

    void move(const MoveTurn& move) { move_turn = move; }

    void shoot(const ShootTurn& shoot) { shoot_turn = shoot; }

    void ping(const PingTurn& ping) { ping_turn = ping; }

    void print() {
        if (move_turn.has_value()) move_turn.value().print();
        if (shoot_turn.has_value()) shoot_turn.value().print();
        if (ping_turn.has_value()) ping_turn.value().print();
#ifdef ENABLE_DEBUG_DRAW
        proboj_detail::flush_debug_draws();
#endif
        printf(".\n");
        fflush(stdout);
    }
};
