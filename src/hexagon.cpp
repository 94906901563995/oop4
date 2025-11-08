#include "hexagon.h"
#include <cmath>
#include <numbers>

template <Scalar T>
Hexagon<T>::Hexagon(T side) : side(side) {}

template <Scalar T>
double Hexagon<T>::area() const {
    return (3 * std::sqrt(3) / 2) * static_cast<double>(side) * static_cast<double>(side);
}

template <Scalar T>
Point<T> Hexagon<T>::geometricCenter() const {
    return Point<T>(side * std::sqrt(3.0) / 2, side);
}

template <Scalar T>
std::unique_ptr<Point<T>[]> Hexagon<T>::getVertices() const {
    auto vertices = std::make_unique<Point<T>[]>(6);
    
    T centerX = side * std::sqrt(3.0) / 2;
    T centerY = side;
    
    for (int i = 0; i < 6; ++i) {
        T angle = 2 * std::numbers::pi * i / 6;
        T x = centerX + side * std::cos(angle);
        T y = centerY + side * std::sin(angle);
        vertices[i] = Point<T>(x, y);
    }
    
    return vertices;
}

template <Scalar T>
Hexagon<T>::operator double() const {
    return area();
}

template <Scalar T>
std::unique_ptr<Figure<T>> Hexagon<T>::clone() const {
    return std::make_unique<Hexagon<T>>(*this);
}

template <Scalar T>
bool Hexagon<T>::operator==(const Figure<T>& other) const {
    const Hexagon<T>* hexagon = dynamic_cast<const Hexagon<T>*>(&other);
    return hexagon && hexagon->side == side;
}

template class Hexagon<int>;
template class Hexagon<float>;
template class Hexagon<double>;