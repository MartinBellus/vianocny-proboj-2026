#pragma once

#include "proboj.h"
#include <functional>
#include <vector>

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

/// @brief Get squares hit by bullet in next turn
/// @param bullet 
/// @param map 
/// @return All points, that will be hit by bullet in next turn in correct order
std::vector<Point> get_hit_squares(const Bullet&, const Map&);

// TODO daco na policka, na ktore sa da stupat