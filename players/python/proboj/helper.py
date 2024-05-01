from proboj.types import Point, Vec2D, Map, Bullet, TileAttribute
import math

def ray_cast(start : Point, end : Point, map : Map, is_blocking):
    """
    Check if ray from start to end does not hit any blocked square.

    is_blocking : function, that returns true if the square is blocked
    """
    dx = (end-start).x
    dy = (end-start).y

    norm = Point(dx, dy).orthogonal()

    if (dx == 0 and dy ==0) or is_blocking(start, map):
        return start==end
    
    gcd = math.gcd(dx, dy)

    skip_mod = 1<<30
    base_dx = abs(dx)//gcd
    base_dy = abs(dy)//gcd

    period = base_dx + base_dy

    if base_dx%2 and base_dy%2:
        skip_mod = (base_dx + base_dy) // 2
    
    dir = []

    if dx != 0:
        dir.append(Point(dx//abs(dx), 0))

    if dy != 0:
        dir.append(Point(0, dy//abs(dy)))
    
    cur = Point(0, 0)
    
    step = 0

    while cur != end - start:
        step += 1
        mn = 1<<30

        nxt = None

        for d in dir:
            dt = abs(norm.dot(cur + d))
            if dt < mn:
                mn = dt
                nxt = cur + d
        
        cur = nxt

        if step%period != skip_mod and is_blocking(cur + start, map):
            break
    
    return cur + start == end

def get_squares(start : Point, end : Point):
    """
    Get all squares on the line from start to end

    return : Vector of points, that are intersected by the line defined by start and end in correct order
    """
    dx = (end-start).x
    dy = (end-start).y

    norm = Point(dx, dy).orthogonal()

    if dx == 0 and dy == 0:
        return [start]
    
    gcd = math.gcd(dx, dy)
    skip_mod = 1<<30
    base_dx = abs(dx)//gcd
    base_dy = abs(dy)//gcd

    period = base_dx + base_dy

    if base_dx%2 and base_dy%2:
        skip_mod = (base_dx + base_dy) // 2
    
    dir = []

    if dx != 0:
        dir.append(Point(dx//abs(dx), 0))
    
    if dy != 0:
        dir.append(Point(0, dy//abs(dy)))

    cur = Point(0, 0)
    step = 0

    ret = [start]
    
    while cur != end - start:
        step += 1
        mn = 1<<30

        nxt = None

        for d in dir:
            dt = abs(norm.dot(cur + d))
            if dt < mn:
                mn = dt
                nxt = cur + d
    
        cur = nxt

        if step%period != skip_mod:
            ret.append(cur + start)
    
    return ret

def get_hit_square(bullet : Bullet, map : Map):
    """
    Get squares hit by the bullet in the next turn

    return : All points, that will be hit by bullet in next turn in correct order
    """

    dir = bullet.direction
    gcd = math.gcd(dir.x, dir.y)

    reduced_dir = Point(dir.x//gcd, dir.y//gcd)

    current = bullet.current.into_point()

    offset = bullet.target

    last = (bullet.current + bullet.direction.into_vec2d()).into_point()

    dx = reduced_dir.x
    dy = reduced_dir.y

    norm = reduced_dir.orthogonal()
    

    if not map.is_inside(bullet.current.into_point()):
        return []
    
    
    attr = map.get_attributes(current)

    if (dx == 0 and dy == 0) or (attr & TileAttribute.BLOCKS_BULLETS):
        return [current]
    
    dir = []

    if dx != 0:
        dir.append(Point(dx//abs(dx), 0))
    
    if dy != 0:
        dir.append(Point(0, dy//abs(dy)))
    
    dx = abs(dx)
    dy = abs(dy)

    skip_mod = 1<<30
    period = dx + dy

    if dx%2 and dy%2:
        skip_mod = (dx + dy) // 2
    
    cur = current - offset
    
    ret = [current]

    step = cur.manhattan_dist()

    if cur.dot(reduced_dir) < 0:
        step = period-step
    
    while cur != last - offset:
        step += 1
        mn = 1<<30

        nxt = None

        for d in dir:
            dt = abs(norm.dot(cur + d))
            if dt < mn:
                mn = dt
                nxt = cur + d
        
        cur = nxt

        if step%period != skip_mod:
            ret.append(cur + offset)
            
            pt = cur + offset

            if not map.is_inside(pt):
                break
            attr = map.get_attributes(pt)

            if attr & TileAttribute.BLOCKS_BULLETS:
                break
    return ret