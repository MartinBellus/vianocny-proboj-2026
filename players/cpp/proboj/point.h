#pragma once

#include<iostream>
#include<compare>

struct Point{
    int x = 0, y = 0;
    Point(int ,int);
    Point() = default;
    long long dist2() const;
    double euclidean_dist() const;
    unsigned manhattan_dist() const;
    Point ort() const;
    friend Point operator+(const Point &, const Point&);
    friend Point operator-(const Point &, const Point&);
    friend Point operator/(const Point &, int);
    auto operator<=>(const Point&) const = default;
    friend std::ostream& operator<<(std::ostream &, const Point&);
};

// Add hash to Point
namespace std {
    template <>
    struct hash<Point> {
        std::size_t operator()(const Point& c) const {
            std::size_t result = c.x + 10294*c.y;
            return result;
        }
    };
}


/// @brief Calculate the dot product of `lhs` and `rhs
/// @param lhs 
/// @param rhs 
/// @return Dot product of `lhs` and `rhs`
long long dot(const Point&, const Point&);