#pragma once

#include "figure.h"
#include <cmath>

template <Scalar T>
class Hexagon : public Figure<T> {
public:
    Hexagon() = default;
    Hexagon(T side);
    
    double area() const override;
    Point<T> geometricCenter() const override;
    std::unique_ptr<Point<T>[]> getVertices() const override;
    operator double() const override;
    std::unique_ptr<Figure<T>> clone() const override;
    bool operator==(const Figure<T>& other) const override;

private:
    T side = 0;
};