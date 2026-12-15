pub mod comms;
pub mod helper;
pub mod types;

#[cfg(not(feature = "disable-debug-draw"))]
use std::cell::RefCell;
use std::io::{self, Write};

pub use comms::{run, run_with_io};
pub use helper::{get_hit_squares, get_squares, predict_bomb, ray_cast};
pub use types::*;

pub const DEFAULT_DEBUG_COLOR: u32 = 0xff0000;

/// Implement this trait to define a Proboj bot.
pub trait Bot {
    fn init(&mut self, world: &World, turn: u32) -> BotClass;
    fn turn(&mut self, world: &World, turn: u32) -> Turn;
}

#[derive(Debug, Clone, PartialEq, Default)]
pub struct World {
    pub map: Map,
    pub my_bot: MyBot,
    pub my_bot_id: i32,
    pub my_team_id: i32,
    pub visible_bots: Vec<OtherBot>,
    pub visible_bullets: Vec<Bullet>,
    pub pings: Vec<Ping>,
    pub spawn_points: Vec<SpawnPoint>,
    pub zones: Vec<Zone>,
}

impl World {
    /// Check if `position` is within vision range and unobstructed from `my_bot.position`.
    pub fn is_visible(&self, position: Point) -> bool {
        let range = self.my_bot.stats().vision_range as i64;
        if (position - self.my_bot.position).dist2() > range * range {
            return false;
        }
        ray_cast(self.my_bot.position, position, |p| {
            self.map.blocks_vision(p)
        })
    }

    /// Check if `my_bot` can occupy `position` without overlapping blocked tiles or visible bots.
    pub fn can_move_to(&self, position: Point) -> bool {
        let my_stats = self.my_bot.stats();
        if !self.map.is_walkable(position, my_stats.width, my_stats.height) {
            return false;
        }

        let (my_lt, my_rb) = my_stats.bounds(position);
        for bot in &self.visible_bots {
            if bot.position == self.my_bot.position {
                continue;
            }
            let (lt, rb) = bot.stats().bounds(bot.position);
            if my_lt.x <= rb.x && my_rb.x >= lt.x && my_lt.y <= rb.y && my_rb.y >= lt.y {
                return false;
            }
        }
        true
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub struct Turn {
    pub move_target: Option<Point>,
    pub shoot_target: Option<Point>,
    pub ping_action: Option<(Point, u32)>,
}

impl Turn {
    pub fn new() -> Self {
        Self::default()
    }

    pub fn move_to(&mut self, position: Point) -> &mut Self {
        self.move_target = Some(position);
        self
    }

    pub fn shoot(&mut self, position: Point) -> &mut Self {
        self.shoot_target = Some(position);
        self
    }

    pub fn ping(&mut self, position: Point, value: u32) -> &mut Self {
        self.ping_action = Some((position, value));
        self
    }

    pub(crate) fn write_to(&self, writer: &mut impl Write) -> io::Result<()> {
        if let Some(p) = self.move_target {
            writeln!(writer, "MOVE {} {}", p.x, p.y)?;
        }
        if let Some(p) = self.shoot_target {
            writeln!(writer, "SHOOT {} {}", p.x, p.y)?;
        }
        if let Some((p, v)) = self.ping_action {
            writeln!(writer, "PING {} {} {}", p.x, p.y, v)?;
        }
        flush_debug_draws(writer)?;
        writeln!(writer, ".")
    }
}

#[cfg(not(feature = "disable-debug-draw"))]
thread_local! {
    static DEBUG_DRAWS: RefCell<Vec<String>> = const { RefCell::new(Vec::new()) };
}

pub(crate) fn clear_debug_draws() {
    #[cfg(not(feature = "disable-debug-draw"))]
    DEBUG_DRAWS.with(|buf| buf.borrow_mut().clear());
}

pub(crate) fn flush_debug_draws(writer: &mut impl Write) -> io::Result<()> {
    #[cfg(not(feature = "disable-debug-draw"))]
    {
        DEBUG_DRAWS.with(|buf| {
            for cmd in buf.borrow_mut().drain(..) {
                writeln!(writer, "{cmd}")?;
            }
            Ok(())
        })
    }
    #[cfg(feature = "disable-debug-draw")]
    {
        let _ = writer;
        Ok(())
    }
}

/// Draw a debug dot at `pos` with 24-bit RGB `color` (e.g. `0x00e5ff`).
/// Enabled by default; compiled as a NOOP with `--features disable-debug-draw`.
#[inline]
pub fn debug_draw_dot(pos: impl Into<Vec2D>, color: u32) {
    #[cfg(not(feature = "disable-debug-draw"))]
    {
        let p = pos.into();
        DEBUG_DRAWS.with(|buf| {
            buf.borrow_mut()
                .push(format!("DEBUG_DOT {} {} {}", p.x, p.y, color & 0xFFFFFF));
        });
    }
    #[cfg(feature = "disable-debug-draw")]
    let _ = (pos, color);
}

/// Draw a debug line from `start` to `end` with 24-bit RGB `color` (e.g. `0xff9500`).
/// Enabled by default; compiled as a NOOP with `--features disable-debug-draw`.
#[inline]
pub fn debug_draw_line(start: impl Into<Vec2D>, end: impl Into<Vec2D>, color: u32) {
    #[cfg(not(feature = "disable-debug-draw"))]
    {
        let s = start.into();
        let e = end.into();
        DEBUG_DRAWS.with(|buf| {
            buf.borrow_mut().push(format!(
                "DEBUG_LINE {} {} {} {} {}",
                s.x,
                s.y,
                e.x,
                e.y,
                color & 0xFFFFFF
            ));
        });
    }
    #[cfg(feature = "disable-debug-draw")]
    let _ = (start, end, color);
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn can_move_to_checks_bots_and_map() {
        let map = Map::new(8, 8, vec![vec![Tile::Empty; 8]; 8]);
        let world = World {
            map,
            my_bot: MyBot {
                bot_class: BotClass::ShooterBot,
                team_id: 0,
                position: Point::new(4, 4),
                hp: 15,
                shoot_cooldown: 0,
            },
            visible_bots: vec![OtherBot {
                position: Point::new(1, 1),
                bot_class: BotClass::ShooterBot,
                team_id: 0,
            }],
            ..World::default()
        };

        assert!(!world.can_move_to(Point::new(2, 3)));
        assert!(world.can_move_to(Point::new(2, 4)));
        assert!(!world.can_move_to(Point::new(0, 0)));
    }
}
