from proboj.types import BotClassStats, BotClass, Tile, TileAttribute

BOT_CLASS_STATS = {
    BotClass.SHOOTER_BOT: BotClassStats(3, 3, 40, 15, 5, 10, 5, 5),
    BotClass.HEALER_BOT: BotClassStats(3, 3, 15, 10, 2, 5, -1, 2),
    BotClass.BOMBER_BOT: BotClassStats(3, 3, 20, 10, 5, 5, 0, 3),
    BotClass.MINER_BOT: BotClassStats(3, 3, 8, 30, 4, 0, 10, 20),
    BotClass.UNKNOWN: BotClassStats(0, 0, 0, 0, 0, 0, 0, 0),
}

SEE_THROUGH_BUSH_RANGE = 5