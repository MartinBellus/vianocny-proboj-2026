#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <unordered_set>
#include "bot.h"

typedef unsigned short us;

/// @brief zisti, ci je bod position v mape
/// @param position bod
/// @param width sirka mapy
/// @param height vyska mapy
/// @return vrati true, ked je bod v mape
bool in_map(Point position, int width, int height){
    return position.x < 0 || position.y < 0 || position.x >= width ||
    position.y >= height;
}

enum TileType{
    Empty = 0,
    Wall = 1,
    Water = 2,
    Bush = 3,
    Spawn = 4,
    Zone = 5,
    TileType_SIZE = 6
};

enum BotClass{
    ShooterBot = 1,
    BotClass_SIZE = 2
};

/// @brief struct reprexentujuci bod
/// @param x x-ova suradnica
/// @param y y-ova suradnica
struct Point{
    int x;
    int y;

    Point(int x, int y){
        this->x = x;
        this->y = y;
    }

    Point(){}

    bool operator==(const Point &p) const{
        return this->x == p.x && this->y == p.y;
    }
};

class MyHashFunction{
    public:
    size_t operator()(const struct Point &p)const{
        return (p.x * 10007+ p.y); //maybe change 
    }
};

/// @brief struct reprezentujuci hernu map
/// @param width sirka mapy
/// @param height vyska mapy
/// @param fields 2d vector, v ktorom su ulozene policka mapy
struct Map{
    int width;
    int height;
    std::vector<std::vector<TileType>> fields;

    Map(int width, int height, std::vector<std::vector<TileType>> fields){
        this->width = width;
        this->height = height;
        this->fields = fields;
    }

    Map(){}

    TileType get_fields(Point position){
        if (!in_map(position, width, height)){
            std::cerr << "Point out of map\n";
            exit(1);
        }
        return fields[position.y][position.x]; // maybe wont work
    }
};

/// @brief struct reprezentujuci bota, za ktoreho tahas
/// @param bot_class botova classa
/// @param team_id ID tymu, b ktorom dany bot je
/// @param position momentalna pozicia bota
/// @param hp zivoty bota
/// @param shoot_cooldown cas do dalsieho mozneho vystrelu
struct MyBot{
    BotClass bot_class;
    int team_id;
    Point position;
    int hp;
    int shoot_cooldown;

    MyBot(BotClass bot_class, int team_id, Point position, int hp, int shoot_cooldown){
        this->bot_class = bot_class;
        this->team_id = team_id;
        this->position = position;
        this->hp = hp;
        this->shoot_cooldown = shoot_cooldown;
    }

    MyBot(){}
};

/// @brief struct reprezentujuci zvyznych botov na mape
/// @param position pozicia ineho bota
/// @param bot_class clasa ineho bota
/// @param team_id ID tymu ineho bota
struct OtherBot {
    Point position;
    BotClass bot_class;
    int team_id;

    OtherBot(Point position, BotClass bot_class, int team_id){
        this->position = position;
        this->bot_class = bot_class;
        this->team_id = team_id;
    }

    OtherBot(){}
};

enum BulletClass{
    BasicBullet = 1,
    BulletClass_SIZE = 2
};

/// @brief clasa reprezentujuca poziciu s float suradnicami
/// @param x x-ova suradnica
/// @param y y-ova suradnica
struct Vec2D{
    float x;
    float y;

    Vec2D(float x, float y){
        this->x = x;
        this->y = y;
    }

    Vec2D(){}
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
struct Bullet{
    Vec2D position;
    Point direction;
    Point target;
    float speed;
    int ttl;
    float damage;
    BulletClass bullet_class;
    int team_id;

    Bullet(Vec2D position, Point direction, Point target, float speed,
    int ttl, float damage, BulletClass bullet_class, int team_id){
        this->position = position;
        this->direction = direction;
        this->target = target;
        this->speed = speed;
        this->ttl = ttl;
        this->damage = damage;
        this->bullet_class = bullet_class;
        this->team_id = team_id;
    }

    Bullet(){}
};

/// @brief struct reprezentujuci ping na mape
/// @param position pozicia pingu
/// @param value hodnota pingu
/// @param bot_id ID bota, ktory spravil ping
struct Ping{
    Point position;
    int value;
    int bot_id;

    Ping(Point position, int value, int bot_id){
        this->position = position;
        this->value = value;
        this->bot_id = bot_id;
    }

    Ping(){}
};

/// @brief struct reprezentujuci spawn point
/// @param position miesto spawn pointu na mape
/// @param team_id ID tymu, ktoremu prislucha dany spawn point
struct SpawnPoint {
    Point position;
    int team_id;

    SpawnPoint(Point position, int team_id){
        this->position = position;
        this->team_id = team_id;
    }

    SpawnPoint(){}
};

/// @brief struct reprezentujuci vsetky spawny daneho tymu
struct SpawnInfo{
    int bot_id;
    int team_id;
    std::vector<SpawnPoint> spawn_positions;

    SpawnInfo(int bot_id, int team_id, std::vector<SpawnPoint> spawn_positions){
        this->bot_id = bot_id;
        this->team_id = team_id;
        this->spawn_positions = spawn_positions;
    }

    SpawnInfo(){}
};

/// @brief zona, kde sa pripocitavaju body
/// @param centre stred zony
/// @param radius polomer zony
/// @param score skore, ktore tmy dostane za to, ze zostane v zone
struct zone{
    Point centre;
    int radius;
    int score;

    zone(Point centre, int radius, int score){
        this->centre = centre;
        this->radius = radius;
        this->score = score;
    }

    zone(){}
};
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
            if (tile < 0 || tile >= TileType_SIZE){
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
    if (class_id >= BotClass_SIZE || class_id < 0){
        std::cerr << "Illegal bot class\n";
        exit(7);
    }
    MyBot mybot(static_cast<BotClass>(class_id), team_id, position, hp, shoot_cooldown);
    return mybot;
}

/// @brief precita viditelne body
/// @param lines pocet riadkov, ktore treba precitat
/// @return set Point-ov
std::unordered_set<Point, MyHashFunction> read_visible_positions(int lines){
    std::unordered_set<Point, MyHashFunction> res;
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
        if (class_id >= BotClass_SIZE){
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
        if (bullet_type >= BulletClass_SIZE || bullet_type < 0){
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
std::vector<zone> read_zones(int lines){
    std::vector<zone> res;
    for (int i = 0; i < lines; i++){
        int x, y, radius, score;
        if (scanf("%d %d %d %d", &x, &y, &radius, &score) != 4){
            std::cerr << "Illegal arguments when reading zones\n";
            exit(16);
        }
        res.push_back(zone(Point(x, y), radius, score));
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

/// @brief struct reprezentujuci svet
struct World{
    Map map;
    MyBot my_bot;
    std::unordered_set<Point, MyHashFunction> visible_positions;
    std::vector<OtherBot> bots;
    std::vector<Bullet> bullets;
    std::vector<Ping> pings;
    SpawnInfo spawn_info;
    std::vector<zone> zones;
    int round;

    World(Map map, MyBot my_bot, std::unordered_set<Point, MyHashFunction> visible_positions,
    std::vector<OtherBot> bots, std::vector<Bullet> bullets, std::vector<Ping> pings,
    SpawnInfo spawn_info, std::vector<zone> zones, int round){
        this->map = map;
        this->my_bot = my_bot;
        this->visible_positions = visible_positions;
        this->bots = bots;
        this->bullets = bullets;
        this->pings = pings;
        this->spawn_info = spawn_info;
        this->zones = zones;
        this->round = round;
    }
    World(){round = 0;}
};

/// @brief pomocna struct na nacitanie initu
struct INIT{
    Map map;
    SpawnInfo spawn_info;
    std::vector<zone> zones;

    INIT(Map map, SpawnInfo spawn_info, std::vector<zone> zones){
        this->map = map;
        this->spawn_info = spawn_info;
        this->zones = zones;
    }

    INIT(){};
};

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
void process_turn(Bot bot, World &world, int turn_id){
    parse_turn(world, turn_id);
    Turn turn = bot.turn(world);
    turn.print();
}

/// @brief struct reprezentujuci tah pohybu
/// @param position miesto, kam sa chce hrac pohnut
struct MoveTurn{
    Point position;

    MoveTurn(Point position){
        this->position = position;
    };

    void print(){
        printf("MOVE %d %d", position.x, position.y);
    }
};

/// @brief struct reprezentujuci tah vystrelu
/// @param position miesto, kam chce hrac strielat
struct ShootTurn{
    Point position;

    ShootTurn(Point position){
        this->position = position;
    };

    void print(){
        printf("SHOOT %d %d", position.x, position.y);
    }
};

/// @brief struct reprezentujuci tah pingu
/// @param position pozicia pingu
/// @param value hodnota pingu
struct PingTurn{
    Point position;
    int value;

    PingTurn(Point position, int value){
        this->position = position;
        this->value = value;
    }

    void print(){
        printf("PING %d %d %d", position.x, position.y, value);
    }
};

/// @brief struct reprezentujuci tah
/// @param turn_type typ pohybu, ktory sa ma vykonat
/// @param move_turn pomocna premenna
/// @param shoot_turn pomocna premenna
/// @param ping_turn pomocna premenna
struct Turn{
    int turn_type;
    MoveTurn move_turn;
    ShootTurn shoot_turn;
    PingTurn ping_turn;
    
    void print(){
        if (turn_type == 0){
            move_turn.print();
        }
        if (turn_type == 1){
            shoot_turn.print();
        }
        if (turn_type == 2){
            ping_turn.print();
        }
        printf(".\n");
    }

    Turn(Point position, int turn_type, int value = 0){
        if (turn_type == 0){
            this->move_turn = MoveTurn(position);
            this->turn_type = turn_type;
        } else if (turn_type == 1){
            this->shoot_turn = ShootTurn(position);
            this->turn_type = turn_type;
        } else if (turn_type == 2){
            this->ping_turn = PingTurn(position, value);
            this->turn_type = turn_type;
        } else {
            std::cerr << "Illegal turn_type\n";
            exit(22);
        }

    }

};

