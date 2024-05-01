#include "stats.h"

BotClassStats get_stats(BotClass bot_class){
    // validate class
    if(static_cast<int>(bot_class) == 0 || static_cast<int>(bot_class) >= static_cast<int>(BotClass::MAX)){
        std::cerr << "Wrong bot class in get stats" << std::endl;
        exit(1);
    }

    switch(bot_class){
        case BotClass::ShooterBot:
            return BotClassStats{
                    3,
                    3,
                    40,
                    15,
                    5,
                    10,
                    5,
                    5,
                    5,
                    5
            };
            break;
        
        case BotClass::HealerBot:
            return BotClassStats{
                3, 3, 15, 10, 2, 5, -1, 2, 5, 5
            };
            break;
        
        case BotClass::BomberBot:
            return BotClassStats{
                3, 3, 20, 20, 5, 5, 0, 4, 5, 5
            };
            break;

        case BotClass::MinerBot:
            return BotClassStats{
                3, 3, 8, 30, 4, 0, 10, 20, 5, 5
            };
            break;
        default:
            break;
    }
    return {};
}