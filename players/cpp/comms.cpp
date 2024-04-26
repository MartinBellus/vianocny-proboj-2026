#include "comms.h"
#include "proboj.h"
#include "point.h"
#include "bot.h"
#include <cstdio>

template<typename T>
bool check(int member){
    return member >= 0 && member < static_cast<int>(T::MAX);

}

/// @brief funkcia na nacitanie mapy
/// @param lines pocet riadkov, ktore treba precitat
/// @return vrati mapu
Map read_map(int lines){
    int width, height;
    if (scanf("%d %d", &width, &height) != 2){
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
            if (scanf("%d", &tile) != 1){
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
    if (scanf("%d %d %d %d", &x, &y, &class_id, &team_id) != 4){
        std::cerr << "Missing bot arguments\n";
        exit(6);
    }
    if (scanf("%d", &hp) != 1){
        std::cerr << "Missing bot arguments\n";
        exit(6);
    }
    if (scanf("%d", &shoot_cooldown) != 1){
        std::cerr << "Missing bot arguments\n";
        exit(6);
    }
    Point position(x ,y);
    if (!check<BotClass>(class_id)){
        std::cerr << "Illegal bot class\n";
        exit(7);
    }
    MyBot mybot(static_cast<BotClass>(class_id), team_id, position, hp, shoot_cooldown);
    return mybot;
}

/// @brief precita viditelne body
/// @param lines pocet riadkov, ktore treba precitat
/// @return set Point-ov
std::unordered_set<Point> read_visible_positions(int lines){
    std::unordered_set<Point> res;
    for(int i = 0; i < lines; i++){
        int x, y;
        if (scanf("%d %d", &x, &y) != 2){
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
        if (scanf("%d %d %d %d", &x, &y, &class_id, &team_id) != 4){
            std::cerr << "Invalid OtherBot arguments\n";
            exit(9);
        }
        if (!check<BotClass>(class_id)){
            std::cerr << "Invalid bot class id\n";
            exit(10);
        }
        res.push_back(OtherBot(Point(x,y), static_cast<BotClass>(class_id), team_id));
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
        if (scanf("%f %f %d %d %d %d %f %d %f %d %d", &curx, &cury, &dirx, &diry,
            &targetx, &targety, &speed, &ttl, &damage, &bullet_type, &team_id) !=  11){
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
        if (scanf("%d %d %d %d", &x, &y, &value, &bot_id)!= 4){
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
        if (scanf("%d %d %d %d", &x, &y, &radius, &score) != 4){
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
    if (scanf("%d %d", &bot_id, &team_id) != 2){
        std::cerr << "Illegal arguments when reading spawn info\n";
        exit(14);
    }
    for(int i = 1; i < lines; i++){
        int x, y;
        int team_id2;
        if (scanf("%d %d %d", &x, &y, &team_id2) != 3){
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
        if (scanf("%s %d", &s, &lines) != 2 || s.compare(".") == 0){
            break;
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
    INIT init = parse_init();
    world.map = init.map;
    world.spawn_info = init.spawn_info;
    world.zones = init.zones;
    world.round = turn;
    int bot_class = bot.init(world.map, turn);
    printf("%d\n", bot_class);
    printf(".\n");
}

/// @brief nacitanie stavu v danom tahu
/// @param world world
/// @param turn_number cislo tahu 
void parse_turn(World &world, int turn_id){
    world.round = turn_id;
    while(1){
        std::string s;
        int lines;
        if (scanf("%s %d", &s, &lines) !=2 || s.compare(".") == 0){
            break;
        }
        if (!s.compare("MY_BOT")){
            world.my_bot = read_my_bot(lines);
        } else if (!s.compare("VISIBLE_POINTroundS")){
            world.visible_positions = read_visible_positions(lines);
        } else if (!s.compare("VISIBLE_BOTS")){
            world.bots = read_bots(lines);
        } else if (!s.compare("VISIBLE_BULLETS")){
            world.bullets = read_bullets(lines);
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
    Turn turn = bot.turn(world);
    turn.print();
}