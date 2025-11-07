#ifndef FIGURE_H
#define FIGURE_H

#include "Point.h"
#include <memory>
#include <vector>
#include <iostream>
#include <concepts>

template<ScalarType T>
class Figure {
protected:
    std::vector<std::unique_ptr<Point<T>>> vertices;

public:
    Figure() = default;
    
    virtual ~Figure() = default;
    
    Figure(const Figure& other) {
        vertices.reserve(other.vertices.size());
        for (const auto& vertex : other.vertices) {
            vertices.push_back(std::make_unique<Point<T>>(*vertex));
        }
    }
    
    Figure& operator=(const Figure& other) {
        if (this != &other) {
            vertices.clear();
            vertices.reserve(other.vertices.size());
            for (const auto& vertex : other.vertices) {
                vertices.push_back(std::make_unique<Point<T>>(*vertex));
            }
        }
        return *this;
    }
    
    Figure(Figure&& other) noexcept = default;
    Figure& operator=(Figure&& other) noexcept = default;
    
    virtual Point<T> getGeometricCenter() const {
        if (vertices.empty()) {
            return Point<T>(0, 0);
        }
        
        T sum_x = 0;
        T sum_y = 0;
        for (const auto& vertex : vertices) {
            sum_x += vertex->getX();
            sum_y += vertex->getY();
        }
        
        return Point<T>(sum_x / static_cast<T>(vertices.size()), 
                       sum_y / static_cast<T>(vertices.size()));
    }
    
    virtual double getArea() const = 0;
    
    virtual void printVertices(std::ostream& os) const {
        os << "Vertices: ";
        for (size_t i = 0; i < vertices.size(); ++i) {
            os << *vertices[i];
            if (i < vertices.size() - 1) {
                os << ", ";
            }
        }
    }
    
    virtual void print(std::ostream& os) const {
        Point<T> center = getGeometricCenter();
        os << "Geometric center: " << center << ", ";
        printVertices(os);
        os << ", Area: " << getArea();
    }
    
    virtual bool operator==(const Figure& other) const {
        if (vertices.size() != other.vertices.size()) {
            return false;
        }
        for (size_t i = 0; i < vertices.size(); ++i) {
            if (*vertices[i] != *other.vertices[i]) {
                return false;
            }
        }
        return true;
    }
    
    virtual bool operator!=(const Figure& other) const {
        return !(*this == other);
    }
    
    operator double() const {
        return getArea();
    }
    
    size_t getVertexCount() const {
        return vertices.size();
    }
    
    const Point<T>& getVertex(size_t index) const {
        return *vertices[index];
    }
};

template<ScalarType T>
std::ostream& operator<<(std::ostream& os, const Figure<T>& figure) {
    figure.print(os);
    return os;
}

#endif // FIGURE_H

