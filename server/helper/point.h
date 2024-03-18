#ifndef POINT_H
#define POINT_H

#include<iostream>
#include<compare>

struct Point{
    int x, y;
    Point(int ,int);
    Point(){};
    long long dist2();
    double euclidean_dist();
    unsigned manhattan_dist();
    Point ort();
    Point rotate(double);
    friend Point operator+(Point &, Point);
    friend Point operator-(Point &, Point);
    auto operator<=>(const Point&) const = default;
    friend std::ostream& operator<<(std::ostream &, Point);
};

int dot(Point, Point);

#endif
