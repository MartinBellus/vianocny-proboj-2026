use crate::types::{BombExplosion, Bullet, BulletType, Map, Point, Vec2D};

fn gcd(mut a: i64, mut b: i64) -> i64 {
    a = a.abs();
    b = b.abs();
    while b != 0 {
        let t = a % b;
        a = b;
        b = t;
    }
    a
}

/// Core discrete ray marching matching the server's `ray_marching` algorithm.
fn march(
    start: Point,
    end: Point,
    offset: Point,
    (dx, dy): (i64, i64),
    mut is_blocking: impl FnMut(Point) -> bool,
) -> Vec<Point> {
    if (dx == 0 && dy == 0) || is_blocking(start) {
        return vec![start];
    }

    let mut dirs = [Point::ZERO; 2];
    let mut dir_len = 0;
    if dx != 0 {
        dirs[dir_len] = Point::new(dx.signum() as i32, 0);
        dir_len += 1;
    }
    if dy != 0 {
        dirs[dir_len] = Point::new(0, dy.signum() as i32);
        dir_len += 1;
    }

    let (abs_dx, abs_dy) = (dx.abs(), dy.abs());
    let period = abs_dx + abs_dy;
    let skip_mod = if abs_dx % 2 != 0 && abs_dy % 2 != 0 {
        period / 2
    } else {
        i64::MAX
    };

    let mut cx = start.x as i64 - offset.x as i64;
    let mut cy = start.y as i64 - offset.y as i64;
    let tx = end.x as i64 - offset.x as i64;
    let ty = end.y as i64 - offset.y as i64;

    let mut step = (cx.abs() + cy.abs()) % period;
    if cx * dx + cy * dy < 0 {
        step = (period - step) % period;
    }

    let max_steps = (end.x as i64 - start.x as i64).abs() + (end.y as i64 - start.y as i64).abs();
    let mut steps_taken = 0i64;
    let mut ret = vec![start];

    while (cx != tx || cy != ty) && steps_taken < max_steps {
        step += 1;
        steps_taken += 1;
        let mut best_dt = i64::MAX;
        let mut nx = cx + dirs[0].x as i64;
        let mut ny = cy + dirs[0].y as i64;
        for &d in &dirs[..dir_len] {
            let (cand_x, cand_y) = (cx + d.x as i64, cy + d.y as i64);
            let dt = (dy * cand_x - dx * cand_y).abs();
            if dt < best_dt {
                best_dt = dt;
                nx = cand_x;
                ny = cand_y;
            }
        }
        cx = nx;
        cy = ny;

        if step % period != skip_mod {
            let pt = Point::new((cx + offset.x as i64) as i32, (cy + offset.y as i64) as i32);
            ret.push(pt);
            if is_blocking(pt) {
                break;
            }
        }
    }

    ret
}

fn reduced(start: Point, end: Point) -> (i64, i64) {
    let dx = end.x as i64 - start.x as i64;
    let dy = end.y as i64 - start.y as i64;
    let g = gcd(dx, dy);
    if g == 0 {
        (0, 0)
    } else {
        (dx / g, dy / g)
    }
}

/// Check if the ray from `start` to `end` reaches `end` without hitting a blocked square.
pub fn ray_cast(start: Point, end: Point, is_blocking: impl FnMut(Point) -> bool) -> bool {
    march(start, end, start, reduced(start, end), is_blocking).last() == Some(&end)
}

/// Get all grid squares intersected by the line from `start` to `end` in order.
pub fn get_squares(start: Point, end: Point) -> Vec<Point> {
    march(start, end, start, reduced(start, end), |_| false)
}

/// Predict where and when a `BombBullet` will explode (and its in-bounds 3x3 blast squares).
pub fn predict_bomb(bullet: &Bullet, map: &Map) -> Option<BombExplosion> {
    if bullet.bullet_type != BulletType::BombBullet || bullet.ttl <= 0 {
        return None;
    }

    let mut pos = bullet.position;
    let target_vec = Vec2D::from(bullet.target);
    let (center, turns_left) = (1..=bullet.ttl)
        .find_map(|t| {
            let next = pos + bullet.direction;
            let hit = (target_vec - pos).dot(target_vec - next) <= 0.0;
            pos = next;
            hit.then_some((bullet.target, t))
        })
        .unwrap_or_else(|| (pos.get_square(), bullet.ttl));

    let squares = (-1..=1)
        .flat_map(|dy| (-1..=1).map(move |dx| center + Point::new(dx, dy)))
        .filter(|&p| map.is_inside(p))
        .collect();

    Some(BombExplosion {
        center,
        turns_left,
        squares,
    })
}

/// Get all squares hit by `bullet` on the next tick (for `BombBullet`, only if it detonates next tick).
pub fn get_hit_squares(bullet: &Bullet, map: &Map) -> Vec<Point> {
    if bullet.bullet_type == BulletType::BombBullet {
        return predict_bomb(bullet, map)
            .filter(|e| e.turns_left == 1)
            .map_or_else(Vec::new, |e| e.squares);
    }

    let current = bullet.position.get_square();
    if !map.is_inside(current) {
        return Vec::new();
    }
    let last = (bullet.position + bullet.direction).get_square();
    let dir = (
        bullet.reduced_direction.x as i64,
        bullet.reduced_direction.y as i64,
    );
    march(current, last, bullet.target, dir, |p| map.blocks_bullets(p))
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::types::{BulletType, Tile, Vec2D};

    #[test]
    fn squares_diagonal_and_straight() {
        assert_eq!(
            get_squares(Point::new(0, 0), Point::new(2, 0)),
            vec![Point::new(0, 0), Point::new(1, 0), Point::new(2, 0)]
        );
        assert_eq!(
            get_squares(Point::new(0, 0), Point::new(2, 2)),
            vec![Point::new(0, 0), Point::new(1, 1), Point::new(2, 2)]
        );
    }

    #[test]
    fn ray_cast_blocked_by_wall() {
        let map = Map::new(
            4,
            1,
            vec![vec![Tile::Empty, Tile::Empty, Tile::Wall, Tile::Empty]],
        );
        assert!(ray_cast(Point::new(0, 0), Point::new(1, 0), |p| {
            map.blocks_vision(p)
        }));
        assert!(!ray_cast(Point::new(0, 0), Point::new(3, 0), |p| {
            map.blocks_vision(p)
        }));
    }

    #[test]
    fn hit_squares_stops_at_wall() {
        let map = Map::new(
            6,
            1,
            vec![vec![
                Tile::Empty,
                Tile::Empty,
                Tile::Empty,
                Tile::Wall,
                Tile::Empty,
                Tile::Empty,
            ]],
        );
        let bullet = Bullet::new(
            Vec2D::new(0.0, 0.0),
            Point::new(1, 0),
            Point::new(5, 0),
            5.0,
            3,
            4.0,
            BulletType::BasicBullet,
            0,
        );
        assert_eq!(
            get_hit_squares(&bullet, &map),
            vec![
                Point::new(0, 0),
                Point::new(1, 0),
                Point::new(2, 0),
                Point::new(3, 0),
            ]
        );
    }

    #[test]
    fn bomb_prediction_and_hit_squares() {
        let mut fields = vec![vec![Tile::Empty; 15]; 10];
        for row in &mut fields {
            row[5] = Tile::Wall;
        }
        let map = Map::new(15, 10, fields);

        // In-flight bomb flying over wall at x=5 toward (10, 5) in 2 ticks.
        let inflight = Bullet::new(
            Vec2D::new(0.0, 5.0),
            Point::new(1, 0),
            Point::new(10, 5),
            5.0,
            4,
            7.0,
            BulletType::BombBullet,
            0,
        );
        let exp = predict_bomb(&inflight, &map).unwrap();
        assert_eq!(exp.center, Point::new(10, 5));
        assert_eq!(exp.turns_left, 2);
        assert_eq!(exp.squares.len(), 9);
        assert!(get_hit_squares(&inflight, &map).is_empty());

        // Detonates next tick when overshooting target.
        let detonating = Bullet::new(
            Vec2D::new(7.0, 5.0),
            Point::new(1, 0),
            Point::new(10, 5),
            5.0,
            3,
            7.0,
            BulletType::BombBullet,
            0,
        );
        let exp2 = predict_bomb(&detonating, &map).unwrap();
        assert_eq!(exp2.center, Point::new(10, 5));
        assert_eq!(exp2.turns_left, 1);
        assert_eq!(get_hit_squares(&detonating, &map), exp2.squares);

        // Expires by ttl before reaching target.
        let short_ttl = Bullet::new(
            Vec2D::new(1.0, 1.0),
            Point::new(1, 0),
            Point::new(14, 1),
            5.0,
            2,
            7.0,
            BulletType::BombBullet,
            0,
        );
        let exp3 = predict_bomb(&short_ttl, &map).unwrap();
        assert_eq!(exp3.center, Point::new(11, 1));
        assert_eq!(exp3.turns_left, 2);

        // Corner clamping.
        let corner = Bullet::new(
            Vec2D::new(2.0, 0.0),
            Point::new(-1, 0),
            Point::new(0, 0),
            5.0,
            4,
            7.0,
            BulletType::BombBullet,
            0,
        );
        let exp4 = predict_bomb(&corner, &map).unwrap();
        assert_eq!(exp4.center, Point::new(0, 0));
        assert_eq!(exp4.turns_left, 1);
        assert_eq!(
            exp4.squares,
            vec![
                Point::new(0, 0),
                Point::new(1, 0),
                Point::new(0, 1),
                Point::new(1, 1),
            ]
        );

        // Non-bomb returns None.
        let basic = Bullet::new(
            Vec2D::new(0.0, 0.0),
            Point::new(1, 0),
            Point::new(5, 0),
            6.0,
            5,
            4.0,
            BulletType::BasicBullet,
            0,
        );
        assert!(predict_bomb(&basic, &map).is_none());
    }
}
