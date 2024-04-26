#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <unordered_set>
#include "bot.h"
#include "internal.h"

void mainloop(){
    Bot bot;
    World world;
    while(1){
        std::string tp;
        int turn_id;
        if(scanf("%s %d", &tp, &turn_id) != 2 || tp.compare("END") == 0){
            break;
        }
        if (tp.compare("INIT") == 0){
            process_init(bot, world, turn_id);
        }
        if (tp.compare("TURN") == 0){
            process_turn(bot, world, turn_id);
        }
    }
}
