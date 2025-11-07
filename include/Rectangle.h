#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "Figure.h"
#include <cmath>
#include <algorithm>

template<ScalarType T>
class Rectangle : public Figure<T> {
public:
    Rectangle() = default;
    
    Rectangle(const Point<T>& center, T width, T height) {
        T half_width = width / 2;
        T half_height = height / 2;
        
        this->vertices.push_back(std::make_unique<Point<T>>(
            center.getX() - half_width, center.getY() - half_height));
        this->vertices.push_back(std::make_unique<Point<T>>(
            center.getX() + half_width, center.getY() - half_height));
        this->vertices.push_back(std::make_unique<Point<T>>(
            center.getX() + half_width, center.getY() + half_height));
        this->vertices.push_back(std::make_unique<Point<T>>(
            center.getX() - half_width, center.getY() + half_height));
    }
    
    Rectangle(const Rectangle& other) : Figure<T>(other) {}
    
    Rectangle& operator=(const Rectangle& other) {
        if (this != &other) {
            Figure<T>::operator=(other);
        }
        return *this;
    }
    
    Rectangle(Rectangle&& other) noexcept = default;
    Rectangle& operator=(Rectangle&& other) noexcept = default;
    
    double getArea() const override {
        if (this->vertices.size() != 4) {
            return 0.0;
        }
        
        T width = std::abs(this->vertices[1]->getX() - this->vertices[0]->getX());
        T height = std::abs(this->vertices[2]->getY() - this->vertices[1]->getY());
        
        return static_cast<double>(width * height);
    }
    
    T getWidth() const {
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

#endif // RECTANGLE_H

