#include "rhomb.h"

template <Scalar T>
Rhombus<T>::Rhombus(T diagonal1, T diagonal2) : d1(diagonal1), d2(diagonal2) {}

template <Scalar T>
double Rhombus<T>::area() const {
    return static_cast<double>(d1) * static_cast<double>(d2) / 2.0;
}

template <Scalar T>
Point<T> Rhombus<T>::geometricCenter() const {
    return Point<T>(d1 / 2, d2 / 2);
}

template <Scalar T>
std::unique_ptr<Point<T>[]> Rhombus<T>::getVertices() const {
    auto vertices = std::make_unique<Point<T>[]>(4);
    vertices[0] = Point<T>(d1 / 2, 0);
    vertices[1] = Point<T>(d1, d2 / 2);
    vertices[2] = Point<T>(d1 / 2, d2);
    vertices[3] = Point<T>(0, d2 / 2);
    return vertices;
}

template <Scalar T>
Rhombus<T>::operator double() const {
    return area();
}

template <Scalar T>
std::unique_ptr<Figure<T>> Rhombus<T>::clone() const {
    return std::make_unique<Rhombus<T>>(*this);
}

template <Scalar T>
bool Rhombus<T>::operator==(const Figure<T>& other) const {
    const Rhombus<T>* rhomb = dynamic_cast<const Rhombus<T>*>(&other);
    return rhomb && rhomb->d1 == d1 && rhomb->d2 == d2;
}

template class Rhombus<int>;
template class Rhombus<float>;
template class Rhombus<double>;