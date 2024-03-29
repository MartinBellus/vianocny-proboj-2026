#include "point.h"
#include<math.h>

using namespace std;

Point::Point(int x,int y) : x(x), y(y) {}

long long Point::dist2() const{
    return x*x + y*y;
}

double Point::euclidean_dist() const{
    return sqrt(dist2());
}

unsigned Point::manhattan_dist() const{
    return abs(x) + abs(y);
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

int dot(const Point& lhs, const Point& rhs){
    return lhs.x*rhs.x + lhs.y*rhs.y;
}

int gcd(int a,int b){
    if(a < b)
        swap(a,b);
    if(b == 0)
        return a;
    return gcd(b, a%b);
}