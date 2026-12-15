#pragma once

#include "proboj.h"
#include <functional>
#include <optional>
#include <vector>

/// @brief Predicted detonation info for a BombBullet
struct BombExplosion {
    Point center;
    int turns_left;
    std::vector<Point> squares;
};

/// @brief Check if ray from start to end does not hit any blocked square
/// @param start 
/// @param end 
/// @param map 
/// @param isBlocking function, that returns true if the square is blocked 
/// @return `true` if the ray reaches the end, `false` otherwise
bool ray_cast(const Point&, const Point&, const Map&, std::function<bool(const Point&, const Map&)>);

/// @brief Get all squares hit by the line defined by start and end
/// @param start 
/// @param end 
/// @return Vector of points, that are intersected by the line defined by start and end in correct order
std::vector<Point> get_squares(const Point&, const Point&);

/// @brief Predict where and when a BombBullet will explode (and its in-bounds 3x3 blast squares).
/// @param bullet
/// @param map
/// @return Explosion info, or `std::nullopt` if `bullet` is not a live BombBullet.
std::optional<BombExplosion> predict_bomb(const Bullet&, const Map&);

/// @brief Get squares hit by bullet in next turn (for BombBullet, non-empty only if it detonates next turn)
/// @param bullet 
/// @param map 
/// @return All points, that will be hit by bullet in next turn in correct order
std::vector<Point> get_hit_squares(const Bullet&, const Map&);