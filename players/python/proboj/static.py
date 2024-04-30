from proboj.types import BotClassStats, BotClass, Tile, TileAttribute

BOT_CLASS_STATS = {
    BotClass.SHOOTER_BOT: BotClassStats(3, 3, 25, 15, 5, 10, 5, 5),
    BotClass.UNKNOWN: BotClassStats(0, 0, 0, 0, 0, 0, 0, 0),
}

SEE_THROUGH_BUSH_RANGE = 5