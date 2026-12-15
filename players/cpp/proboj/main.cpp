#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <unordered_set>
#include "bot.h"
#include "proboj.h"
#include "comms.h"

int main(){
    Bot bot;
    World world;
    while(true){
        std::string tp;
        int turn_id;
        if(!(std::cin >> tp)){
            return 0;
        }
        if(!(std::cin >> turn_id)){
            std::cerr << "Unexpected line " << tp << std::endl;
            return 1;
        }
        if (tp == "INIT"){
            process_init(bot, world, turn_id);
        } else if (tp == "TURN"){
            process_turn(bot, world, turn_id);
        } else {
            std::cerr << "Unexpected round type " << tp << std::endl;
            return 1;
        }
    }
}