from proboj.types import BotClassStats, BotClass, Tile, TileAttribute

BOT_CLASS_STATS = {
    BotClass.SHOOTER_BOT: BotClassStats(3, 3, 26, 15, 5, 6, 4, 5),
    BotClass.HEALER_BOT: BotClassStats(3, 3, 36, 20, 3, 10, -2, 3),
    BotClass.BOMBER_BOT: BotClassStats(3, 3, 24, 12, 7, 5, 7, 4),
    BotClass.MINER_BOT: BotClassStats(3, 3, 14, 26, 6, 0, 11, 30),
    BotClass.UNKNOWN: BotClassStats(0, 0, 0, 0, 0, 0, 0, 0),
}

SEE_THROUGH_BUSH_RANGE = 7