#ifndef RHOMBUS_H
#define RHOMBUS_H

#include "Figure.h"
#include <cmath>

template<ScalarType T>
class Rhombus : public Figure<T> {
public:
    Rhombus() = default;
    
    Rhombus(const Point<T>& center, T diagonal1, T diagonal2) {
        T half_diag1 = diagonal1 / 2;
        T half_diag2 = diagonal2 / 2;
        
        this->vertices.push_back(std::make_unique<Point<T>>(
            center.getX(), center.getY() - half_diag1));
        this->vertices.push_back(std::make_unique<Point<T>>(
            center.getX() + half_diag2, center.getY()));
        this->vertices.push_back(std::make_unique<Point<T>>(
            center.getX(), center.getY() + half_diag1));
        this->vertices.push_back(std::make_unique<Point<T>>(
            center.getX() - half_diag2, center.getY()));
    }
    
    Rhombus(const Rhombus& other) : Figure<T>(other) {}
    
    Rhombus& operator=(const Rhombus& other) {
        if (this != &other) {
            Figure<T>::operator=(other);
        }
        return *this;
    }
    
    Rhombus(Rhombus&& other) noexcept = default;
    Rhombus& operator=(Rhombus&& other) noexcept = default;
    
    double getArea() const override {
        if (this->vertices.size() != 4) {
            return 0.0;
        }
        
        T diagonal1 = std::abs(this->vertices[2]->getY() - this->vertices[0]->getY());
        T diagonal2 = std::abs(this->vertices[1]->getX() - this->vertices[3]->getX());
        
        return static_cast<double>(diagonal1 * diagonal2 / 2);
    }
    
    T getDiagonal1() const {
        if (this->vertices.size() != 4) {
            return 0;
        }
        return std::abs(this->vertices[2]->getY() - this->vertices[0]->getY());
    }
    
    T getDiagonal2() const {
        if (this->vertices.size() != 4) {
            return 0;
        }
        return std::abs(this->vertices[1]->getX() - this->vertices[3]->getX());
    }
};

#endif // RHOMBUS_H

