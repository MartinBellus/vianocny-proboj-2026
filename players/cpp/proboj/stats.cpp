#include "stats.h"

BotClassStats get_stats(BotClass bot_class) {
    // validate class
    if (static_cast<int>(bot_class) == 0 ||
        static_cast<int>(bot_class) >= static_cast<int>(BotClass::MAX)) {
        std::cerr << "Wrong bot class in get stats" << std::endl;
        exit(1);
    }

    switch (bot_class) {
        case BotClass::ShooterBot:
            return BotClassStats{3, 3, 25, 15, 5, 7, 4, 7, 5, 5};
            break;

        case BotClass::HealerBot:
            return BotClassStats{3, 3, 55, 20, 2, 20, -1, 3, 5, 5};
            break;

        case BotClass::BomberBot:
            return BotClassStats{3, 3, 30, 10, 8, 5, 10, 3, 5, 5};
            break;

        case BotClass::MinerBot:
            return BotClassStats{3, 3, 10, 30, 8, 0, 18, 50, 5, 5};
            break;
        default:
            break;
    }
    return {};
}