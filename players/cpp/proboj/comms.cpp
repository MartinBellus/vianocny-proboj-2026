#include "comms.h"
#include "proboj.h"
#include "point.h"
#include "bot.h"
#include "stats.h"
#include <cstdio>
#include <iostream>
#include <sstream>
#include <utility>

#ifdef ENABLE_DEBUG_DRAW
namespace proboj_detail {
namespace {
std::vector<std::string> pending_debug_draws;

std::string clean_color(const std::string& color) {
    std::string out;
    out.reserve(color.size());
    for (char c : color) {
        if (c != '\n' && c != '\r') out.push_back(c);
    }
    return out.empty() ? "#ff0000" : out;
}
}  // namespace

void clear_debug_draws() {
    pending_debug_draws.clear();
}

void flush_debug_draws() {
    for (const auto& cmd : pending_debug_draws) {
        printf("%s\n", cmd.c_str());
    }
    pending_debug_draws.clear();
}

void push_debug_dot(float x, float y, const std::string& color) {
    std::ostringstream oss;
    oss << "DEBUG_DOT " << x << " " << y << " " << clean_color(color);
    pending_debug_draws.push_back(oss.str());
}

void push_debug_line(float x1, float y1, float x2, float y2,
                     const std::string& color) {
    std::ostringstream oss;
    oss << "DEBUG_LINE " << x1 << " " << y1 << " " << x2 << " " << y2 << " "
        << clean_color(color);
    pending_debug_draws.push_back(oss.str());
}
}  // namespace proboj_detail
#endif

template<typename T>
bool check(int member){
    return member >= 0 && member < static_cast<int>(T::MAX);

}

/// @brief funkcia na nacitanie mapy
/// @param lines pocet riadkov, ktore treba precitat
/// @return vrati mapu
Map read_map(int lines){
    int width, height;
    if (!(std::cin >> width >> height)){
        std::cerr << "Missing map size arguments\n";
        exit(1);
    }
    if (std::min(width, height) < 1){
        std::cerr << "Invalid map size\n";
        exit(2);
    }
    if (height != lines-1){
        std::cerr << "Invalid input size\n";
        exit(4);
    }
    std::vector<std::vector<TileType>> fields(height, std::vector<TileType>(width));
    for(int i = 0; i < height; i++){
        for(int j = 0; j < width; j++){
            int tile;
            if (!(std::cin >> tile)){
                std::cerr << "Invalid character in map\n";
                exit(3);
            }
            if (!check<TileType>(tile)){
                std::cerr << "Illegal tile type in map\n";
                exit(5);
            }
            fields[i][j] = static_cast<TileType>(tile);
        }
    }
    return Map(width, height, fields);
}

/// @brief funkcia, ktora precita informacie o mojom botovi
/// @param lines pocet riadkov
/// @return instanciu MyBot
MyBot read_my_bot(int lines){
    int x, y;
    int class_id, team_id, hp, shoot_cooldown;
    if (!(std::cin >> x >> y >> class_id >> team_id >> hp >> shoot_cooldown)){
        std::cerr << "Missing bot arguments\n";
        exit(6);
    }
    Point position(x ,y);
    if (!check<BotClass>(class_id)){
        std::cerr << "Illegal bot class\n";
        exit(7);
    }
    MyBot mybot(static_cast<BotClass>(class_id), team_id, position, hp, shoot_cooldown);
    mybot.stats = get_stats(mybot.bot_class);
    return mybot;
}

/// @brief precita viditelne body
/// @param lines pocet riadkov, ktore treba precitat
/// @return set Point-ov
std::unordered_set<Point> read_visible_positions(int lines){
    std::unordered_set<Point> res;
    for(int i = 0; i < lines; i++){
        int x, y;
        if (!(std::cin >> x >> y)){
            std::cerr << "Missing position arguments\n";
        }
        res.insert(Point(x, y));
    }
    return res;
}

/// @brief funkcia, ktora precita info o ostatnych botoch
/// @param lines pocet riadkov
/// @return vrati info o ostatnych botoch
std::vector<OtherBot> read_bots(int lines){
    std::vector<OtherBot> res;
    for(int i = 0; i < lines; i++){
        int x, y;
        int class_id, team_id;
        if (!(std::cin >> x >> y >> class_id >> team_id)){
            std::cerr << "Invalid OtherBot arguments\n";
            exit(9);
        }
        if (!check<BotClass>(class_id)){
            std::cerr << "Invalid bot class id\n";
            exit(10);
        }
        res.push_back(OtherBot(Point(x,y), static_cast<BotClass>(class_id), team_id));
        res.back().stats = get_stats(res.back().bot_class);
    }
    return res;
}

/// @brief ktora precita info o strelach
/// @param lines pocet riadkov na ktorych je info o strelach
/// @return vrati vector Bullet
std::vector<Bullet> read_bullets(int lines){
    std::vector<Bullet> res;
    for(int i = 0; i < lines; i++){
        float curx, cury, speed, damage;
        int dirx, diry, targetx, targety;
        int ttl, bullet_type, team_id;
        if (!(std::cin >> curx >> cury >> dirx >> diry >> targetx >> targety >> speed >> ttl >> damage >> bullet_type >> team_id)){
                std::cerr << "Something went wrong\n";
                exit(11);
            }
        if (!check<BulletClass>(bullet_type)){
            std::cerr << "Illegal bullet type\n";
            exit(12);
        }
        res.push_back(Bullet(Vec2D(curx, cury), Point(dirx, diry), 
        Point(targetx, targety), speed, ttl, damage, 
        static_cast<BulletClass>(bullet_type), team_id));
    }
    return res;
}

/// @brief precita pingy
/// @param lines pocet riadkov, na ktorych su 
/// @return vrati vector Ping-ov
std::vector<Ping> read_pings(int lines){
    std::vector<Ping> res;
    for(int i = 0; i < lines; i++){
        int x, y;
        int value, bot_id;
        if (!(std::cin >> x >> y >> value >> bot_id)){
            std::cerr << "Illegal ping arguments\n";
            exit(13);
        }
        res.push_back(Ping(Point(x, y), value, bot_id));
    }
    return res;
}

/// @brief precita info o zonach
/// @param lines pocet riadkov, na ktorych je to info
/// @return vector zone
std::vector<Zone> read_zones(int lines){
    std::vector<Zone> res;
    for (int i = 0; i < lines; i++){
        int x, y, radius, score;
        if (!(std::cin >> x >> y >> radius >> score)){
            std::cerr << "Illegal arguments when reading zones\n";
            exit(16);
        }
        res.push_back(Zone(Point(x, y), radius, score));
    }
    return res;
}

/// @brief precita info o spawn pointoch
/// @param lines pocet riadkov, na ktorych je to info
/// @return SpawnInfo
SpawnInfo read_spawn_info(int lines){
    std::vector<SpawnPoint> spawn_positions;
    int bot_id, team_id;
    if (!(std::cin >> bot_id >> team_id)){
        std::cerr << "Illegal arguments when reading spawn info\n";
        exit(14);
    }
    for(int i = 1; i < lines; i++){
        int x, y;
        int team_id2;
        if (!(std::cin >> x >> y >> team_id2)){
            std::cerr << "Illegal arguments when reading spawn info\n";
            exit(15);
        }

        spawn_positions.push_back(SpawnPoint(Point(x, y), team_id2));
    }
    return SpawnInfo(bot_id, team_id, spawn_positions);
}

/// @brief nacitanie inutu
/// @return vrati INIT
INIT parse_init(){
    INIT init;
    while(1){
        std::string s;
        int lines;
        if(!(std::cin >> s) || s == ".")
            break;
        if(!(std::cin >> lines)){
            std::cerr << "Wrong input" << std::endl;
            exit(1);
        }
        if (!s.compare("MAP")){
            init.map = read_map(lines);
        } else if (!s.compare("SPAWN_INFO")){
            init.spawn_info = read_spawn_info(lines);
        } else if (!s.compare("ZONES")){
            init.zones = read_zones(lines);
        } else {
            std::cerr << "Wrong Init argument\n";
            exit(17);
        }
    }
    return init;
}

/// @brief spracovanie initu
/// @param bot bot
/// @param world svet
/// @param turn cislo tahu
void process_init(Bot &bot, World &world, int turn){
    std::cerr << "Init start" << std::endl;
    INIT init = parse_init();
    std::cerr << "Init end" << std::endl;
    if (init.map.has_value()) {
        world.map = std::move(init.map.value());
    }
    world.my_bot_id = init.spawn_info.bot_id;
    world.my_team_id = init.spawn_info.team_id;
    world.spawn_points = std::move(init.spawn_info.spawn_positions);
    world.zones = std::move(init.zones);
#ifdef ENABLE_DEBUG_DRAW
    proboj_detail::clear_debug_draws();
#endif
    BotClass bot_class = bot.get_init(world, turn);
    world.my_bot.stats = get_stats(static_cast<BotClass>(bot_class));
    printf("%d\n", static_cast<int>(bot_class));
    printf(".\n");
    fflush(stdout);
}

/// @brief nacitanie stavu v danom tahu
/// @param world world
/// @param turn_number cislo tahu 
void parse_turn(World &world, int turn_id){
    while(1){
        std::string s;
        int lines;
        if(!(std::cin >> s) || s == ".")
            break;
        if(!(std::cin >> lines)){
            std::cerr << "Wrong format" << std::endl;
            exit(1);
        }
        if (!s.compare("MY_BOT")){
            world.my_bot = read_my_bot(lines);
        } else if (!s.compare("VISIBLE_BOTS")){
            world.visible_bots = read_bots(lines);
        } else if (!s.compare("VISIBLE_BULLETS")){
            world.visible_bullets = read_bullets(lines);
        } else if (!s.compare("MAP")){
            world.map = read_map(lines);
        } else if (!s.compare("PINGS")){
            world.pings = read_pings(lines);
        } else if (!s.compare("ZONES")){
            world.zones = read_zones(lines);
        } else {
            std::cerr << "Illegal argument when reading turn\n";
            exit(18);
        }
    }
}

/// @brief spracovanie tahu
/// @param bot 
/// @param world 
/// @param turn_id 
void process_turn(Bot& bot, World& world, int turn_id){
    parse_turn(world, turn_id);
#ifdef ENABLE_DEBUG_DRAW
    proboj_detail::clear_debug_draws();
#endif
    Turn turn = bot.get_turn(world, turn_id);
    turn.print();
}