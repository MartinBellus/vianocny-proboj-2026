
class Bullet{
public:
    /// @brief Constructor
    /// @param Point Source position
    /// @param Point Target position
    /// @param unsigned short Damage
    /// @param unsigned short Owner id
    /// @param unsigned float speed
    Bullet(const Point& source, const Point& target, unsigned short damage, unsigned short owner_id, float speed)
        : source(source), target(target), damage(damage), owner_id(owner_id), speed(speed) {}
    
    /// @brief Do a step of the bullet
    /// @return intersected positions
    std::vector<Point> tick();

private:
    float x;
    float y;
    unsigned damage;
    unsigned short owner_id;
    float speed;
    float remaining_range;
    const Point source;
    const Point target;
}