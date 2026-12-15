#pragma once

#include <cmath>
#include "point.h"

struct Vec2D{
    float x;
    float y;
    Vec2D(): x(0), y(0){}  
    Vec2D(float x, float y): x(x), y(y){}  
    explicit Vec2D(const Point& p)
        : x(static_cast<float>(p.x)), y(static_cast<float>(p.y)) {}
    Vec2D operator+(const Vec2D& rhs) const{
        return Vec2D(x + rhs.x, y + rhs.y);
    }
    Vec2D operator-(const Vec2D& rhs) const{
        return Vec2D(x - rhs.x, y - rhs.y);
    }
    Vec2D operator*(float rhs) const{
        return Vec2D(x * rhs, y * rhs);
    }
    Vec2D operator/(float rhs) const{
        return Vec2D(x / rhs, y / rhs);
    }

    Vec2D operator+=(const Vec2D& rhs){
        x += rhs.x;
        y += rhs.y;
        return *this;
    }
    Vec2D operator-=(const Vec2D& rhs){
        x -= rhs.x;
        y -= rhs.y;
        return *this;
    }
    Vec2D operator*=(float rhs){
        x *= rhs;
        y *= rhs;
        return *this;
    }
    Vec2D operator/=(float rhs){
        x /= rhs;
        y /= rhs;
        return *this;
    }
    float operator*(const Vec2D& rhs) const{
        return x*rhs.x + y*rhs.y;
    }
    
    float length() const{
        return std::sqrt(x*x + y*y);
    }
    Vec2D normalize() const{
        float len = length();
        return len > 0.0f ? *this / len : Vec2D(0.0f, 0.0f);
    }
    Point get_square() const{
        return Point((int) round(x), (int) round(y));
    }
};