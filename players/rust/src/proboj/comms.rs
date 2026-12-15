use std::io::{self, BufRead, BufWriter, Write};
use std::str::{FromStr, SplitWhitespace};

use crate::types::{
    BotClass, Bullet, BulletType, Map, MyBot, OtherBot, Ping, Point, SpawnPoint, Tile, Vec2D, Zone,
};
use crate::{clear_debug_draws, Bot, World};

fn parse_err(msg: impl Into<String>) -> io::Error {
    io::Error::new(io::ErrorKind::InvalidData, msg.into())
}

fn read_line<'a>(reader: &mut impl BufRead, buf: &'a mut String) -> io::Result<&'a str> {
    buf.clear();
    if reader.read_line(buf)? == 0 {
        return Err(parse_err("unexpected EOF"));
    }
    Ok(buf.trim())
}

fn next<T: FromStr>(parts: &mut SplitWhitespace<'_>) -> io::Result<T> {
    parts
        .next()
        .ok_or_else(|| parse_err("missing token"))?
        .parse()
        .map_err(|_| parse_err("invalid token"))
}

macro_rules! parse_str {
    ($line:expr => $($t:ty),+ $(,)?) => {{
        let line: &str = $line;
        let mut parts = line.split_whitespace();
        let vals = ($(next::<$t>(&mut parts)?,)+);
        if parts.next().is_some() {
            return Err(parse_err(format!("unexpected trailing tokens: {line}")));
        }
        vals
    }};
}

macro_rules! parse_line {
    ($r:expr, $buf:expr => $($t:ty),+ $(,)?) => {{
        let line = read_line($r, $buf)?;
        parse_str!(line => $($t),+)
    }};
}

fn read_map(r: &mut impl BufRead, lines: usize, buf: &mut String) -> io::Result<Map> {
    if lines == 0 {
        return Err(parse_err("MAP block has 0 lines"));
    }
    let (width, height) = parse_line!(r, buf => i32, i32);
    if width < 1 || height < 1 || lines != height as usize + 1 {
        return Err(parse_err(format!(
            "invalid MAP dimensions {width}x{height} for {lines} lines"
        )));
    }
    let mut fields = Vec::with_capacity(height as usize);
    for _ in 0..height {
        let row: Vec<Tile> = read_line(r, buf)?
            .split_whitespace()
            .map(|tok| {
                let raw: u32 = tok
                    .parse()
                    .map_err(|_| parse_err(format!("invalid tile: {tok}")))?;
                Tile::try_from(raw).map_err(|_| parse_err(format!("unknown tile: {raw}")))
            })
            .collect::<io::Result<_>>()?;
        if row.len() != width as usize {
            return Err(parse_err(format!(
                "MAP row expected {width} tiles, got {}",
                row.len()
            )));
        }
        fields.push(row);
    }
    Ok(Map::new(width, height, fields))
}

fn read_blocks(r: &mut impl BufRead, world: &mut World, buf: &mut String) -> io::Result<()> {
    loop {
        let header = read_line(r, buf)?;
        if header == "." {
            return Ok(());
        }
        let (name, lines) = parse_str!(header => String, usize);

        match name.as_str() {
            "MAP" => world.map = read_map(r, lines, buf)?,
            "MY_BOT" => {
                if lines != 3 {
                    return Err(parse_err(format!("MY_BOT expected 3 lines, got {lines}")));
                }
                let (x, y, cls, team_id) = parse_line!(r, buf => i32, i32, u32, i32);
                let (hp,) = parse_line!(r, buf => i32);
                let (shoot_cooldown,) = parse_line!(r, buf => i32);
                world.my_bot = MyBot {
                    bot_class: BotClass::from(cls),
                    team_id,
                    position: Point::new(x, y),
                    hp,
                    shoot_cooldown,
                };
            }
            "VISIBLE_BOTS" => {
                world.visible_bots = (0..lines)
                    .map(|_| {
                        let (x, y, cls, team_id) = parse_line!(r, buf => i32, i32, u32, i32);
                        Ok(OtherBot {
                            position: Point::new(x, y),
                            bot_class: BotClass::from(cls),
                            team_id,
                        })
                    })
                    .collect::<io::Result<_>>()?;
            }
            "VISIBLE_BULLETS" => {
                world.visible_bullets = (0..lines)
                    .map(|_| {
                        let (cx, cy, dx, dy, tx, ty, speed, ttl, damage, btype, team_id) = parse_line!(
                            r, buf => f32, f32, i32, i32, i32, i32, f32, i32, f32, u32, i32
                        );
                        Ok(Bullet::new(
                            Vec2D::new(cx, cy),
                            Point::new(dx, dy),
                            Point::new(tx, ty),
                            speed,
                            ttl,
                            damage,
                            BulletType::from(btype),
                            team_id,
                        ))
                    })
                    .collect::<io::Result<_>>()?;
            }
            "PINGS" => {
                world.pings = (0..lines)
                    .map(|_| {
                        let (x, y, value, bot_id) = parse_line!(r, buf => i32, i32, u32, i32);
                        Ok(Ping {
                            position: Point::new(x, y),
                            value,
                            bot_id,
                        })
                    })
                    .collect::<io::Result<_>>()?;
            }
            "SPAWN_INFO" => {
                if lines == 0 {
                    return Err(parse_err("SPAWN_INFO block has 0 lines"));
                }
                let (bot_id, team_id) = parse_line!(r, buf => i32, i32);
                world.my_bot_id = bot_id;
                world.my_team_id = team_id;
                world.spawn_points = (1..lines)
                    .map(|_| {
                        let (x, y, spawn_team) = parse_line!(r, buf => i32, i32, i32);
                        Ok(SpawnPoint {
                            position: Point::new(x, y),
                            team_id: spawn_team,
                        })
                    })
                    .collect::<io::Result<_>>()?;
            }
            "ZONES" => {
                world.zones = (0..lines)
                    .map(|_| {
                        let (x, y, radius, score) = parse_line!(r, buf => i32, i32, i32, i32);
                        Ok(Zone {
                            center: Point::new(x, y),
                            radius,
                            score,
                        })
                    })
                    .collect::<io::Result<_>>()?;
            }
            _ => {
                for _ in 0..lines {
                    read_line(r, buf)?;
                }
            }
        }
    }
}

/// Run the bot loop reading from `reader` and writing responses to `writer`.
pub fn run_with_io(
    bot: &mut impl Bot,
    mut reader: impl BufRead,
    mut writer: impl Write,
) -> io::Result<()> {
    let mut world = World::default();
    let mut buf = String::new();

    loop {
        buf.clear();
        if reader.read_line(&mut buf)? == 0 {
            return Ok(());
        }
        let line = buf.trim();
        if line.is_empty() {
            continue;
        }
        let (kind, turn_num) = parse_str!(line => String, u32);

        read_blocks(&mut reader, &mut world, &mut buf)?;

        match kind.as_str() {
            "INIT" => {
                clear_debug_draws();
                let bot_class = bot.init(&world, turn_num);
                world.my_bot.bot_class = bot_class;
                writeln!(writer, "{}\n.", bot_class as u8)?;
                writer.flush()?;
            }
            "TURN" => {
                clear_debug_draws();
                let turn = bot.turn(&world, turn_num);
                turn.write_to(&mut writer)?;
                writer.flush()?;
            }
            _ => return Err(parse_err(format!("unknown round type: {kind}"))),
        }
    }
}

/// Run the bot using standard input and output.
pub fn run(mut bot: impl Bot) {
    let stdin = io::stdin();
    let stdout = io::stdout();
    if let Err(e) = run_with_io(&mut bot, stdin.lock(), BufWriter::new(stdout.lock())) {
        eprintln!("{e}");
        std::process::exit(1);
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::{debug_draw_dot, debug_draw_line, Turn};

    struct DummyBot {
        seen_maps: Vec<(i32, i32)>,
        seen_turns: Vec<u32>,
    }

    impl Bot for DummyBot {
        fn init(&mut self, world: &World, turn: u32) -> BotClass {
            self.seen_maps.push((world.map.width, world.map.height));
            self.seen_turns.push(turn);
            BotClass::ShooterBot
        }

        fn turn(&mut self, world: &World, turn: u32) -> Turn {
            self.seen_turns.push(turn);
            let mut t = Turn::default();
            t.move_to(world.my_bot.position + Point::new(1, 0));
            t.shoot(Point::new(0, 0));
            t.ping(Point::new(1, 1), 2);
            debug_draw_dot(world.my_bot.position, 0x00e5ff);
            debug_draw_line(world.my_bot.position, Point::new(0, 0), 0xff9500);
            t
        }
    }

    #[test]
    fn init_turn_and_respawn_without_map() {
        let input = "\
INIT 0
MAP 3
2 2
0 1
2 3
SPAWN_INFO 2
0 1
0 0 1
ZONES 1
1 1 7 20
.
TURN 0
MY_BOT 3
1 1 1 1
15
0
VISIBLE_BOTS 1
0 0 2 0
VISIBLE_BULLETS 1
0.5 0.5 1 0 3 0 6 4 4 1 0
PINGS 1
1 1 3 0
UNKNOWN_BLOCK 1
ignored payload
.
INIT 12
SPAWN_INFO 2
0 1
0 0 1
ZONES 1
1 1 7 20
.
";
        let mut bot = DummyBot {
            seen_maps: Vec::new(),
            seen_turns: Vec::new(),
        };
        let mut out = Vec::new();
        run_with_io(&mut bot, io::Cursor::new(input), &mut out).unwrap();

        assert_eq!(bot.seen_maps, vec![(2, 2), (2, 2)]);
        assert_eq!(bot.seen_turns, vec![0, 0, 12]);

        let output = String::from_utf8(out).unwrap();
        #[cfg(not(feature = "disable-debug-draw"))]
        let expected = "\
1
.
MOVE 2 1
SHOOT 0 0
PING 1 1 2
DEBUG_DOT 1 1 58879
DEBUG_LINE 1 1 0 0 16749824
.
1
.
";
        #[cfg(feature = "disable-debug-draw")]
        let expected = "\
1
.
MOVE 2 1
SHOOT 0 0
PING 1 1 2
.
1
.
";
        assert_eq!(output, expected);
    }
}
