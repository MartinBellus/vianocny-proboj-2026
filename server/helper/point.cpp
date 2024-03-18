#include "point.h"
#include<math.h>

using namespace std;

Point::Point(int x,int y) : x(x), y(y) {}

long long Point::dist2(){
    return x*x + y*y;
}

double Point::euclidean_dist(){
    return sqrt(dist2());
}

unsigned Point::manhattan_dist(){
    return abs(x) + abs(y);
}

Point Point::ort(){
    return Point(y, -x);
}

Point operator+(Point &lhs, Point rhs){
    return Point(lhs.x + rhs.x, lhs.y + rhs.y);
}

Point operator-(Point &lhs, Point rhs){
    return Point(lhs.x - rhs.x, lhs.y - rhs.y);
}

bool operator==(Point lhs, Point rhs){
    return lhs.x == rhs.x && lhs.y == rhs.y;
}

ostream& operator<<(ostream &os, Point a){
    os << "(x = " << a.x << ", y = " << a.y << ")";
    return os;
}

int dot(Point lhs, Point rhs){
    return lhs.x*rhs.x + lhs.y*rhs.y;
}
