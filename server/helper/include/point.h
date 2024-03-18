#ifndef POINT_H
#define POINT_H

#include<iostream>
#include<compare>

struct Point{
    int x, y;
    Point(int ,int);
    Point(){};
    long long dist2() const;
    double euclidean_dist() const;
    unsigned manhattan_dist() const;
    Point ort();
    Point rotate(double);
    friend Point operator+(const Point &, const Point&);
    friend Point operator-(const Point &, const Point&);
    auto operator<=>(const Point&) const = default;
    friend std::ostream& operator<<(std::ostream &, const Point&);
};

int dot(const Point&, const Point&);

#endif
