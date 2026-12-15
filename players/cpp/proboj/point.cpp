#include "point.h"
#include <cmath>
#include <cstdlib>

using namespace std;

Point::Point(int x,int y) : x(x), y(y) {}

long long Point::dist2() const{
    return (long long)x * x + (long long)y * y;
}

double Point::euclidean_dist() const{
    return sqrt(dist2());
}

unsigned Point::manhattan_dist() const{
    return static_cast<unsigned>(std::llabs((long long)x) + std::llabs((long long)y));
}

Point Point::ort() const{
    return Point(y, -x);
}

Point operator+(const Point &lhs, const Point &rhs){
    return Point(lhs.x + rhs.x, lhs.y + rhs.y);
}

Point operator-(const Point &lhs, const Point& rhs){
    return Point(lhs.x - rhs.x, lhs.y - rhs.y);
}

Point operator/(const Point &lhs, int rhs){
    return Point(lhs.x / rhs, lhs.y / rhs);
}

bool operator==(const Point& lhs, const Point& rhs){
    return lhs.x == rhs.x && lhs.y == rhs.y;
}

ostream& operator<<(ostream &os, const Point& a){
    os << "(x = " << a.x << ", y = " << a.y << ")";
    return os;
}

long long dot(const Point& lhs, const Point& rhs){
    return (long long)lhs.x * rhs.x + (long long)lhs.y * rhs.y;
}