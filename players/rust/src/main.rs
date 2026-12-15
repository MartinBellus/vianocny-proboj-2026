use proboj::{debug_draw_dot, debug_draw_line, Bot, BotClass, Point, Turn, World};
use rand::Rng;

struct MyBot;

impl Bot for MyBot {
    fn init(&mut self, _world: &World, _turn: u32) -> BotClass {
        eprintln!("Nepouzivame print!/println!.");
        // vratte classu vasho bota
        BotClass::ShooterBot
    }

    fn turn(&mut self, world: &World, _turn: u32) -> Turn {
        let mut rng = rand::rng();
        let mut turn = Turn::default();

        // shoot at (0, 0)
        let shoot_target = Point::new(0, 0);
        turn.shoot(shoot_target);

        // move in random direction (ignored if both deltas are nonzero)
        let position = world.my_bot.position;
        let delta = Point::new(rng.random_range(-1..=1), rng.random_range(-1..=1));
        let next_pos = position + delta;
        turn.move_to(next_pos);

        // ping at (0, 0) with value 1
        turn.ping(Point::new(0, 0), 1);

        // Lokalny debug_draw_* je zapnuty defaultne
        // (pri submite cez `make` sa kompiluje s `--features disable-debug-draw` ako NOOP)
        debug_draw_dot(next_pos, 0x00e5ff);
        debug_draw_line(position, shoot_target, 0xff9500);

        turn
    }
}

fn main() {
    proboj::run(MyBot);
}
