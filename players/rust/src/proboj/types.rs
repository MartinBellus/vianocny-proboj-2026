use std::fmt;
use std::ops::{Add, AddAssign, Div, DivAssign, Index, Mul, MulAssign, Neg, Sub, SubAssign};

pub const SEE_THROUGH_BUSH_RANGE: i32 = 7;
pub const RESPAWN_TIME: i32 = 8;
pub const MAX_PING_VALUE: u32 = 4;

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash, Default)]
#[repr(u8)]
pub enum Tile {
    #[default]
    Empty = 0,
    Wall = 1,
    Water = 2,
    Bush = 3,
    Spawn = 4,
    Zone = 5,
}

impl Tile {
    pub const fn blocks_vision(self) -> bool {
        matches!(self, Tile::Wall)
    }
    pub const fn blocks_movement(self) -> bool {
        matches!(self, Tile::Wall | Tile::Water)
    }
    pub const fn blocks_bullets(self) -> bool {
        matches!(self, Tile::Wall)
    }
    pub const fn conceals_bots(self) -> bool {
        matches!(self, Tile::Bush)
    }
}

impl TryFrom<u32> for Tile {
    type Error = ();
    fn try_from(v: u32) -> Result<Self, ()> {
        match v {
            0 => Ok(Tile::Empty),
            1 => Ok(Tile::Wall),
            2 => Ok(Tile::Water),
            3 => Ok(Tile::Bush),
            4 => Ok(Tile::Spawn),
            5 => Ok(Tile::Zone),
            _ => Err(()),
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash, Default)]
#[repr(u8)]
pub enum BotClass {
    #[default]
    Unknown = 0,
    ShooterBot = 1,
    HealerBot = 2,
    BomberBot = 3,
    MinerBot = 4,
}

impl From<u32> for BotClass {
    fn from(v: u32) -> Self {
        match v {
            1 => BotClass::ShooterBot,
            2 => BotClass::HealerBot,
            3 => BotClass::BomberBot,
            4 => BotClass::MinerBot,
            _ => BotClass::Unknown,
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Default)]
pub struct BotClassStats {
    pub width: i32,
    pub height: i32,
    pub vision_range: i32,
    pub max_hp: i32,
    pub shoot_cooldown: i32,
    pub bullet_speed: f32,
    pub bullet_damage: f32,
    pub bullet_ttl: i32,
    pub respawn_time: i32,
    pub bush_vision_range: i32,
}

pub(crate) const fn rect_bounds(pos: Point, width: i32, height: i32) -> (Point, Point) {
    (
        Point::new(pos.x - width / 2, pos.y - height / 2),
        Point::new(pos.x + (width - 1) / 2, pos.y + (height - 1) / 2),
    )
}

impl BotClassStats {
    #[allow(clippy::too_many_arguments)]
    const fn new(
        width: i32,
        height: i32,
        vision_range: i32,
        max_hp: i32,
        shoot_cooldown: i32,
        bullet_speed: f32,
        bullet_damage: f32,
        bullet_ttl: i32,
    ) -> Self {
        Self {
            width,
            height,
            vision_range,
            max_hp,
            shoot_cooldown,
            bullet_speed,
            bullet_damage,
            bullet_ttl,
            respawn_time: RESPAWN_TIME,
            bush_vision_range: SEE_THROUGH_BUSH_RANGE,
        }
    }

    pub const fn bounds(self, pos: Point) -> (Point, Point) {
        rect_bounds(pos, self.width, self.height)
    }
}

impl BotClass {
    pub const fn stats(self) -> BotClassStats {
        match self {
            BotClass::ShooterBot => BotClassStats::new(3, 3, 26, 15, 5, 6.0, 4.0, 5),
            BotClass::HealerBot => BotClassStats::new(3, 3, 36, 20, 3, 10.0, -2.0, 3),
            BotClass::BomberBot => BotClassStats::new(3, 3, 24, 12, 7, 5.0, 7.0, 4),
            BotClass::MinerBot => BotClassStats::new(3, 3, 14, 26, 6, 0.0, 11.0, 30),
            BotClass::Unknown => BotClassStats::new(0, 0, 0, 0, 0, 0.0, 0.0, 0),
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash, Default)]
#[repr(u8)]
pub enum BulletType {
    #[default]
    Unknown = 0,
    BasicBullet = 1,
    BombBullet = 2,
}

impl From<u32> for BulletType {
    fn from(v: u32) -> Self {
        match v {
            1 => BulletType::BasicBullet,
            2 => BulletType::BombBullet,
            _ => BulletType::Unknown,
        }
    }
}

macro_rules! impl_vec_ops {
    ($t:ident, $s:ty) => {
        impl Add for $t {
            type Output = Self;
            fn add(self, r: Self) -> Self {
                Self::new(self.x + r.x, self.y + r.y)
            }
        }
        impl Sub for $t {
            type Output = Self;
            fn sub(self, r: Self) -> Self {
                Self::new(self.x - r.x, self.y - r.y)
            }
        }
        impl AddAssign for $t {
            fn add_assign(&mut self, r: Self) {
                self.x += r.x;
                self.y += r.y;
            }
        }
        impl SubAssign for $t {
            fn sub_assign(&mut self, r: Self) {
                self.x -= r.x;
                self.y -= r.y;
            }
        }
        impl Neg for $t {
            type Output = Self;
            fn neg(self) -> Self {
                Self::new(-self.x, -self.y)
            }
        }
        impl Mul<$s> for $t {
            type Output = Self;
            fn mul(self, r: $s) -> Self {
                Self::new(self.x * r, self.y * r)
            }
        }
        impl Div<$s> for $t {
            type Output = Self;
            fn div(self, r: $s) -> Self {
                Self::new(self.x / r, self.y / r)
            }
        }
        impl MulAssign<$s> for $t {
            fn mul_assign(&mut self, r: $s) {
                self.x *= r;
                self.y *= r;
            }
        }
        impl DivAssign<$s> for $t {
            fn div_assign(&mut self, r: $s) {
                self.x /= r;
                self.y /= r;
            }
        }
        impl fmt::Display for $t {
            fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
                write!(f, "({}, {})", self.x, self.y)
            }
        }
    };
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash, PartialOrd, Ord, Default)]
pub struct Point {
    pub x: i32,
    pub y: i32,
}

impl Point {
    pub const ZERO: Self = Self { x: 0, y: 0 };

    pub const fn new(x: i32, y: i32) -> Self {
        Self { x, y }
    }
    pub const fn dist2(self) -> i64 {
        let (x, y) = (self.x as i64, self.y as i64);
        x * x + y * y
    }
    pub fn euclidean_dist(self) -> f64 {
        (self.dist2() as f64).sqrt()
    }
    pub const fn manhattan_dist(self) -> u32 {
        self.x.unsigned_abs().saturating_add(self.y.unsigned_abs())
    }
    pub const fn ort(self) -> Self {
        Self::new(self.y, -self.x)
    }
    pub const fn dot(self, other: Self) -> i64 {
        self.x as i64 * other.x as i64 + self.y as i64 * other.y as i64
    }
}
impl_vec_ops!(Point, i32);

#[derive(Debug, Clone, Copy, PartialEq, Default)]
pub struct Vec2D {
    pub x: f32,
    pub y: f32,
}

impl Vec2D {
    pub const ZERO: Self = Self { x: 0.0, y: 0.0 };

    pub const fn new(x: f32, y: f32) -> Self {
        Self { x, y }
    }
    pub fn length(self) -> f32 {
        (self.x * self.x + self.y * self.y).sqrt()
    }
    pub fn normalize(self) -> Self {
        let len = self.length();
        if len > 0.0 {
            self / len
        } else {
            Self::ZERO
        }
    }
    pub fn dot(self, other: Self) -> f32 {
        self.x * other.x + self.y * other.y
    }
    pub fn get_square(self) -> Point {
        Point::new(self.x.round() as i32, self.y.round() as i32)
    }
}
impl_vec_ops!(Vec2D, f32);

impl From<Point> for Vec2D {
    fn from(p: Point) -> Self {
        Self::new(p.x as f32, p.y as f32)
    }
}

#[derive(Debug, Clone, PartialEq, Eq, Default)]
pub struct Map {
    pub width: i32,
    pub height: i32,
    pub fields: Vec<Vec<Tile>>,
}

impl Map {
    pub fn new(width: i32, height: i32, fields: Vec<Vec<Tile>>) -> Self {
        Self {
            width,
            height,
            fields,
        }
    }

    pub fn is_inside(&self, p: Point) -> bool {
        p.x >= 0 && p.x < self.width && p.y >= 0 && p.y < self.height
    }

    pub fn get(&self, p: Point) -> Option<Tile> {
        self.is_inside(p)
            .then(|| self.fields[p.y as usize][p.x as usize])
    }

    pub fn blocks_vision(&self, p: Point) -> bool {
        self.get(p).is_none_or(Tile::blocks_vision)
    }

    pub fn blocks_movement(&self, p: Point) -> bool {
        self.get(p).is_none_or(Tile::blocks_movement)
    }

    pub fn blocks_bullets(&self, p: Point) -> bool {
        self.get(p).is_none_or(Tile::blocks_bullets)
    }

    pub fn conceals_bots(&self, p: Point) -> bool {
        matches!(self.get(p), Some(Tile::Bush))
    }

    pub fn is_walkable(&self, position: Point, bot_width: i32, bot_height: i32) -> bool {
        let (lt, rb) = rect_bounds(position, bot_width, bot_height);
        if !self.is_inside(lt) || !self.is_inside(rb) {
            return false;
        }
        (lt.x..=rb.x)
            .all(|x| (lt.y..=rb.y).all(|y| !self.blocks_movement(Point::new(x, y))))
    }
}

impl Index<Point> for Map {
    type Output = Tile;
    fn index(&self, p: Point) -> &Tile {
        &self.fields[p.y as usize][p.x as usize]
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub struct MyBot {
    pub bot_class: BotClass,
    pub team_id: i32,
    pub position: Point,
    pub hp: i32,
    pub shoot_cooldown: i32,
}

impl MyBot {
    pub const fn stats(&self) -> BotClassStats {
        self.bot_class.stats()
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub struct OtherBot {
    pub position: Point,
    pub bot_class: BotClass,
    pub team_id: i32,
}

impl OtherBot {
    pub const fn stats(&self) -> BotClassStats {
        self.bot_class.stats()
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Default)]
pub struct Bullet {
    pub position: Vec2D,
    pub direction: Vec2D,
    pub reduced_direction: Point,
    pub target: Point,
    pub speed: f32,
    pub ttl: i32,
    pub damage: f32,
    pub bullet_type: BulletType,
    pub team_id: i32,
}

impl Bullet {
    #[allow(clippy::too_many_arguments)]
    pub fn new(
        position: Vec2D,
        reduced_direction: Point,
        target: Point,
        speed: f32,
        ttl: i32,
        damage: f32,
        bullet_type: BulletType,
        team_id: i32,
    ) -> Self {
        let direction = Vec2D::from(reduced_direction).normalize() * speed;
        Self {
            position,
            direction,
            reduced_direction,
            target,
            speed,
            ttl,
            damage,
            bullet_type,
            team_id,
        }
    }
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct BombExplosion {
    pub center: Point,
    pub turns_left: i32,
    pub squares: Vec<Point>,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub struct Ping {
    pub position: Point,
    pub value: u32,
    pub bot_id: i32,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub struct SpawnPoint {
    pub position: Point,
    pub team_id: i32,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub struct Zone {
    pub center: Point,
    pub radius: i32,
    pub score: i32,
}
