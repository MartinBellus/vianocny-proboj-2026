#pragma once

#include<vector>
#include "point.h"
#include<functional>

/// @brief Continue marching from `current_point` on path `starting_point` -> `end_point`.
/// @param starting_point 
/// @param current_point
/// @param end_point 
/// @param isBlocked function, that tells, if Point p blocked 
/// @param max_ray_range 
/// @return Vector of points, that the ray passes through in order
std::vector<Point> ray_marching(const Point&, const Point&, const Point&, std::function <bool(const Point&)> = [](const Point& p){return false;}, int = 1<<30);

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