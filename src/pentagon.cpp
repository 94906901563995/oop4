#include "pentagon.h"
#include <cmath>
#include <numbers>

template <Scalar T>
Pentagon<T>::Pentagon(T side) : side(side) {}

template <Scalar T>
double Pentagon<T>::area() const {
    return 0.25 * std::sqrt(5.0 * (5.0 + 2.0 * std::sqrt(5.0))) * static_cast<double>(side) * static_cast<double>(side);
}

template <Scalar T>
Point<T> Pentagon<T>::geometricCenter() const {
    T radius = side / (2 * std::sin(std::numbers::pi / 5));
    return Point<T>(radius, radius);
}

template <Scalar T>
std::unique_ptr<Point<T>[]> Pentagon<T>::getVertices() const {
    auto vertices = std::make_unique<Point<T>[]>(5);
    
    T radius = side / (2 * std::sin(std::numbers::pi / 5));
    
    for (int i = 0; i < 5; ++i) {
        T angle = 2 * std::numbers::pi * i / 5 - std::numbers::pi / 2;
        T x = radius + radius * std::cos(angle);
        T y = radius + radius * std::sin(angle);
        vertices[i] = Point<T>(x, y);
    }
    
    return vertices;
}

template <Scalar T>
Pentagon<T>::operator double() const {
    return area();
}

template <Scalar T>
std::unique_ptr<Figure<T>> Pentagon<T>::clone() const {
    return std::make_unique<Pentagon<T>>(*this);
}

template <Scalar T>
bool Pentagon<T>::operator==(const Figure<T>& other) const {
    const Pentagon<T>* pentagon = dynamic_cast<const Pentagon<T>*>(&other);
    return pentagon && pentagon->side == side;
}

template class Pentagon<int>;
template class Pentagon<float>;
template class Pentagon<double>;