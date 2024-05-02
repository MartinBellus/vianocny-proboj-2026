#pragma once

#include<iostream>
#include<compare>
#include <vector>
#include <vec2d.h>

struct Point{
    int x, y;
    Point(int ,int);
    Point(){};
    long long dist2() const;
    double euclidean_dist() const;
    unsigned manhattan_dist() const;
    Point ort() const;
    Point rotate(double) const;
    friend Point operator+(const Point &, const Point&);
    friend Point operator-(const Point &, const Point&);
    friend Point operator/(const Point &, int);
    auto operator<=>(const Point&) const = default;
    friend std::ostream& operator<<(std::ostream &, const Point&);
    Vec2D to_vec2d() const;
};

/// @brief Calculate the dot product of `lhs` and `rhs
/// @param lhs 
/// @param rhs 
/// @return Dot product of `lhs` and `rhs`
long long dot(const Point&, const Point&);

/// @brief Get points inside rectangle defined by 2 points
/// @param left_top
/// @param right_bottom
/// @return Vector of points inside rectangle
/// @note primarily for iteration
std::vector<Point> points_in_rectangle(const Point& left_top, const Point& right_bottom);
