#pragma once

#include<vector>
#include<functional>
#include<numeric>

#include "point.h"
#include "bullet.h"

/// @brief Get all squares, that are intersected by line segment defined by `current`, `last`, `offset` and `reduced_dir`
/// @param current square, that bullet is currently in
/// @param last last square, that bullet will be in
/// @param offset any Point, whose middle lies on the line (bullet target can be used)
/// @param reduced_dir (dx, dy) in reduced form (gcd(dx, dy) = 1)
/// @param isBlocked function, that returns true if square is blocked
/// @return Vector of squares, that are intersected by the line segment in correct order
std::vector<Point> ray_marching(const Point&, const Point&, const Point&, const Point&, std::function <bool(const Point&)> = [](const Point& p){return false;});

/// @brief Get the last point of the ray from `start point` to `end point`
/// @param starting_point 
/// @param end_point 
/// @param isBlocked function, that tells, if Point p blocked 
/// @param max_ray_range
/// @return Last point of ray
Point ray_cast(const Point&,const Point&, std::function <bool(const Point&)> = [](const Point& p){return false;}, int = 1<<30);

/// @brief Get all points, that are visible from `start point` and are closer than `vision range`
/// @param starting_point 
/// @param vision_range 
/// @param isBlocked function, that tells, if Point p blocked 
/// @return Vector of points visible from `start point` 
std::vector<Point> fov(const Point&, int, std::function <bool(const Point&)> = [](const Point& p){return false;});