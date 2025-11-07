#ifndef TRAPEZOID_H
#define TRAPEZOID_H

#include "Figure.h"
#include <cmath>
#include <algorithm>

template<ScalarType T>
class Trapezoid : public Figure<T> {
public:
    Trapezoid() = default;
    
    Trapezoid(const Point<T>& center, T top_base, T bottom_base, T height) {
        T half_top = top_base / 2;
        T half_bottom = bottom_base / 2;
        T half_height = height / 2;
        
        this->vertices.push_back(std::make_unique<Point<T>>(
            center.getX() - half_bottom, center.getY() - half_height));
        this->vertices.push_back(std::make_unique<Point<T>>(
            center.getX() + half_bottom, center.getY() - half_height));
        this->vertices.push_back(std::make_unique<Point<T>>(
            center.getX() + half_top, center.getY() + half_height));
        this->vertices.push_back(std::make_unique<Point<T>>(
            center.getX() - half_top, center.getY() + half_height));
    }
    
    Trapezoid(const Trapezoid& other) : Figure<T>(other) {}
    
    Trapezoid& operator=(const Trapezoid& other) {
        if (this != &other) {
            Figure<T>::operator=(other);
        }
        return *this;
    }
    
    Trapezoid(Trapezoid&& other) noexcept = default;
    Trapezoid& operator=(Trapezoid&& other) noexcept = default;
    
    double getArea() const override {
        if (this->vertices.size() != 4) {
            return 0.0;
        }
        
        T top_base = std::abs(this->vertices[2]->getX() - this->vertices[3]->getX());
        T bottom_base = std::abs(this->vertices[1]->getX() - this->vertices[0]->getX());
        T height = std::abs(this->vertices[2]->getY() - this->vertices[1]->getY());
        
        return static_cast<double>((top_base + bottom_base) * height / 2);
    }
    
    T getTopBase() const {
        if (this->vertices.size() != 4) {
            return 0;
        }
        return std::abs(this->vertices[2]->getX() - this->vertices[3]->getX());
    }
    
    T getBottomBase() const {
        if (this->vertices.size() != 4) {
            return 0;
        }
        return std::abs(this->vertices[1]->getX() - this->vertices[0]->getX());
    }
    
    T getHeight() const {
        if (this->vertices.size() != 4) {
            return 0;
        }
        return std::abs(this->vertices[2]->getY() - this->vertices[1]->getY());
    }
};

#endif // TRAPEZOID_H

