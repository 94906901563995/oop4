#pragma once

#include "point.h"
#include <iostream>
#include <memory>

template <Scalar T>
class Figure {
public:
    virtual ~Figure() = default;

    virtual double area() const = 0;
    
    virtual Point<T> geometricCenter() const = 0;
    virtual std::unique_ptr<Point<T>[]> getVertices() const = 0;
    virtual operator double() const = 0;
    virtual std::unique_ptr<Figure<T>> clone() const = 0;
    virtual bool operator==(const Figure<T>& other) const = 0;
};