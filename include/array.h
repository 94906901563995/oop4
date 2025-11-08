#pragma once

#include <vector>
#include <memory>
#include <stdexcept>
#include <iostream>

template <typename T>
class Array {
public:
    Array() = default;
    ~Array() = default;
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;
    Array(Array&& other) noexcept = default;
    Array& operator=(Array&& other) noexcept = default;

    void add(std::shared_ptr<T> item) {
        data.push_back(std::move(item));
    }

    void remove(size_t index) {
        if (index >= data.size()) {
            throw std::out_of_range("Index out of range");
        }
        data.erase(data.begin() + index);
    }

    const T& operator[](size_t index) const {
        if (index >= data.size()) {
            throw std::out_of_range("Index out of range");
        }
        return *data[index];
    }

    T& operator[](size_t index) {
        if (index >= data.size()) {
            throw std::out_of_range("Index out of range");
        }
        return *data[index];
    }

    size_t size() const {
        return data.size();
    }

    bool empty() const {
        return data.empty();
    }

    double totalArea() const {
        double total = 0.0;
        for (const auto& item : data) {
            total += static_cast<double>(*item);
        }
        return total;
    }

    void moveFrom(Array<T>& other) {
        for (auto& item : other.data) {
            data.push_back(std::move(item));
        }
        other.data.clear();
    }

    void clear() {
        data.clear();
    }

    auto begin() { return data.begin(); }
    auto end() { return data.end(); }
    auto begin() const { return data.begin(); }
    auto end() const { return data.end(); }

private:
    std::vector<std::shared_ptr<T>> data;
};