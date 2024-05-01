from proboj.types import BotClassStats, BotClass, Tile, TileAttribute

BOT_CLASS_STATS = {
    BotClass.SHOOTER_BOT: BotClassStats(3, 3, 25, 15, 5, 7, 4, 7),
    BotClass.HEALER_BOT: BotClassStats(3, 3, 55, 20, 2, 10, -1, 3),
    BotClass.BOMBER_BOT: BotClassStats(3, 3, 30, 10, 8, 5, 10, 3),
    BotClass.MINER_BOT: BotClassStats(3, 3, 10, 30, 8, 0, 18, 50),
    BotClass.UNKNOWN: BotClassStats(0, 0, 0, 0, 0, 0, 0, 0),
}

SEE_THROUGH_BUSH_RANGE = 5