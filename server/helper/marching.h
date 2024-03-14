#ifndef MARCHING_H
#define MARCHING_H

#include<vector>
#include "point.h"
#include<functional>

/// @brief Zistí všetky políčka, cez ktoré prechádza ray začínajúci v `start point` a končiaci v prvom zablokovanom políčku
/// @param Point start point 
/// @param Point end point 
/// @param function<bool(Point)> is Point p blocked? 
/// @param int ray range
/// @return Vector of points, that ray passes through
std::vector<Point> ray_marching(Point, Point, std::function <bool(Point)> = [](Point p){return false;}, int = 1<<30);

/// @brief Zistí posledné políčko, ktoré je bližšie ako `ray range` a je zablokované
/// @param Point start point 
/// @param Point end point 
/// @param function<bool(Point)> is Point p blocked?
/// @param int ray range
/// @return Last point of ray
Point ray_cast(Point, Point, std::function <bool(Point)> = [](Point p){return false;}, int = 1<<30);

/// @brief Zistí, ktoré políčka sú viditeľné z `start point` a sú bližšie ako `vision range`
/// @param Point start point 
/// @param int vision range 
/// @param function<bool(Point)> is Point p blocked? 
/// @return Vector of points visible from `start point` 
std::vector<Point> fov(Point, int, std::function <bool(Point)> = [](Point p){return false;});

#endif
