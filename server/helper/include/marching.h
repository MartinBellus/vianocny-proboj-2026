#pragma once

#include<vector>
#include "point.h"
#include<functional>

/// @brief Get all points, that the ray from `start point` to `end point` passes through
/// @param starting_point 
/// @param end_point 
/// @param isBlocked function, that tells, if Point p blocked 
/// @param max_ray_range 
/// @return Vector of points, that the ray passes through in order
std::vector<Point> ray_marching(Point, Point, std::function <bool(Point)> = [](Point p){return false;}, int = 1<<30);

/// @brief Get the last point of the ray from `start point` to `end point`
/// @param starting_point 
/// @param end_point 
/// @param isBlocked function, that tells, if Point p blocked 
/// @param max_ray_range
/// @return Last point of ray
Point ray_cast(Point, Point, std::function <bool(Point)> = [](Point p){return false;}, int = 1<<30);

/// @brief Get all points, that are visible from `start point` and are closer than `vision range`
/// @param starting_point 
/// @param vision_range 
/// @param isBlocked function, that tells, if Point p blocked 
/// @return Vector of points visible from `start point` 
std::vector<Point> fov(Point, int, std::function <bool(Point)> = [](Point p){return false;});