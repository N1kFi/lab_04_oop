#ifndef POINT_H
#define POINT_H

#include <concepts>
#include <iostream>
#include <cmath>

template<typename T>
concept ScalarType = std::is_arithmetic_v<T>;

template<ScalarType T>
class Point {
private:
    T x_coordinate;
    T y_coordinate;

public:
    Point() : x_coordinate(0), y_coordinate(0) {}
    
    Point(T x, T y) : x_coordinate(x), y_coordinate(y) {}
    
    Point(const Point& other) : x_coordinate(other.x_coordinate), y_coordinate(other.y_coordinate) {}
    
    Point& operator=(const Point& other) {
        if (this != &other) {
            x_coordinate = other.x_coordinate;
            y_coordinate = other.y_coordinate;
        }
        return *this;
    }
    
    T getX() const { return x_coordinate; }
    T getY() const { return y_coordinate; }
    
    void setX(T x) { x_coordinate = x; }
    void setY(T y) { y_coordinate = y; }
    
    double distanceTo(const Point& other) const {
        T dx = x_coordinate - other.x_coordinate;
        T dy = y_coordinate - other.y_coordinate;
        return std::sqrt(static_cast<double>(dx * dx + dy * dy));
    }
    
    bool operator==(const Point& other) const {
        return x_coordinate == other.x_coordinate && y_coordinate == other.y_coordinate;
    }
    
    bool operator!=(const Point& other) const {
        return !(*this == other);
    }
    
    friend std::ostream& operator<<(std::ostream& os, const Point& point) {
        os << "(" << point.x_coordinate << ", " << point.y_coordinate << ")";
        return os;
    }
};

#endif // POINT_H

