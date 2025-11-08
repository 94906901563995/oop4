#pragma once

#include <iostream>
#include <concepts>
#include <memory>

template <typename T>
concept Scalar = std::is_arithmetic_v<T>;

template <Scalar T>
class Point {
public:
    Point(T x = 0, T y = 0) : x(x), y(y) {}

    T getX() const { return x; }
    T getY() const { return y; }
    void setX(T x_val) { x = x_val; }
    void setY(T y_val) { y = y_val; }

    friend std::ostream& operator<<(std::ostream& os, const Point<T>& point) {
        os << "(" << point.x << ", " << point.y << ")";
        return os;
    }

    bool operator==(const Point<T>& other) const {
        return x == other.x && y == other.y;
    }

private:
    T x, y;
};