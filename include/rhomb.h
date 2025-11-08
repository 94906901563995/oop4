#pragma once

#include "figure.h"
#include <cmath>

template <Scalar T>
class Rhombus : public Figure<T> {
public:
    Rhombus() = default;
    Rhombus(T diagonal1, T diagonal2);
    
    double area() const override;
    Point<T> geometricCenter() const override;
    std::unique_ptr<Point<T>[]> getVertices() const override;
    operator double() const override;
    std::unique_ptr<Figure<T>> clone() const override;
    bool operator==(const Figure<T>& other) const override;

private:
    T d1 = 0, d2 = 0;
};