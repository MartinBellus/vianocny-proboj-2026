#pragma once

#include<iostream>
#include<compare>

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
};

/// @brief Calculate the dot product of `lhs` and `rhs
/// @param lhs 
/// @param rhs 
/// @return Dot product of `lhs` and `rhs`
int dot(const Point&, const Point&);

int gcd(int, int);