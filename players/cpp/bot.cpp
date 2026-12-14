#include "proboj.h"
#include "bot.h"

#include <random>

using namespace std;

BotClass Bot::get_init(const World &world, int turn_num){
    cerr << "Nepouzivame cout/printf." << endl;
    // vratte classu vasho bota
    return BotClass::ShooterBot;
}

Turn Bot::get_turn(const World &world, int turn_num){
    static mt19937 rng(random_device{}());
    static uniform_int_distribution<int> dist(-1, 1);

    Turn turn;

    // shoot at (0, 0)
    Point shoot_target(0, 0);
    turn.shoot(shoot_target);

    // move in random direction (ignored if both deltas are nonzero)
    Point position = world.my_bot.position;
    Point delta(dist(rng), dist(rng));
    Point next_pos = position + delta;
    turn.move(next_pos);

    // ping at (0, 0) with value 1
    turn.ping(Point(0, 0), 1);

    // Pre zapnutie lokalneho debug_draw_* skompilujte pomocou: make local
    // (bez toho su debug_draw_* pri kompilacii NOOP)
    debug_draw_dot(next_pos, 0x00e5ff);
    debug_draw_line(position, shoot_target, 0xff9500);

    return turn;
}
