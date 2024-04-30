#include "proboj.h"
#include "bot.h"

using namespace std;

BotClass Bot::get_init(const World &world, int turn_num){
    //vratte classu vasho bota
    return BotClass::ShooterBot;
}

Turn Bot::get_turn(const World &world, int turn_num){
    //spravte turn
    Turn turn;
    return turn;
}