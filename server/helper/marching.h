#ifndef MARCHING_H
#define MARCHING_H

#include<vector>
#include "point.h"
#include<functional>

std::vector<Point> ray_marching(Point, Point, std::function <bool(Point)> = [](Point p){return false;}, int = 1<<30);

Point ray_cast(Point, Point, std::function <bool(Point)> = [](Point p){return false;}, int = 1<<30);

std::vector<Point> fov(Point, int, std::function <bool(Point)> = [](Point p){return false;});

#endif
