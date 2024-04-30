#include "proboj.h"
#include "bot.h"

using namespace std;

// TODO nech to vracia enum
BotClass Bot::get_init(const World &world, int turn){
    //vratte classu vasho bota
    return BotClass::ShooterBot;
}

// TODO komentare
Turn Bot::get_turn(const World &world){
    //spravte turn
    Turn turn;
    turn.move_turn = MoveTurn({0,0});
    return turn;
}