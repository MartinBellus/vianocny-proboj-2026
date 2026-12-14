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
            return BotClassStats{3, 3, 26, 15, 5, 6, 4, 5, 8, 7};
            break;

        case BotClass::HealerBot:
            return BotClassStats{3, 3, 36, 20, 3, 10, -2, 3, 8, 7};
            break;

        case BotClass::BomberBot:
            return BotClassStats{3, 3, 24, 12, 7, 5, 7, 4, 8, 7};
            break;

        case BotClass::MinerBot:
            return BotClassStats{3, 3, 14, 26, 6, 0, 11, 30, 8, 7};
            break;
        default:
            break;
    }
    return {};
}