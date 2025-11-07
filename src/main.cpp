#include <iostream>
#include <memory>
#include <string>
#include "Point.h"
#include "Figure.h"
#include "Rectangle.h"
#include "Trapezoid.h"
#include "Rhombus.h"
#include "Array.h"

template<ScalarType T>
void printFigureInfo(const Figure<T>& figure) {
    std::cout << figure << std::endl;
}

template<ScalarType T>
double calculateTotalArea(const Array<std::shared_ptr<Figure<T>>>& figures) {
    double total = 0.0;
    for (size_t i = 0; i < figures.size(); ++i) {
        total += figures[i]->getArea();
    }
    return total;
}

template<ScalarType T>
void processFigures() {
    Array<std::shared_ptr<Figure<T>>> figure_array;
    std::string command;
    
    std::cout << "Enter figure type (rectangle/trapezoid/rhombus) or 'quit' to exit:" << std::endl;
    
    while (std::cin >> command) {
        if (command == "quit") {
            break;
        }
        
        if (command == "rectangle") {
            T center_x, center_y, width, height;
            std::cout << "Enter center (x y) and dimensions (width height): ";
            std::cin >> center_x >> center_y >> width >> height;
            
            Point<T> center(center_x, center_y);
            auto rectangle = std::make_shared<Rectangle<T>>(center, width, height);
            figure_array.pushBack(rectangle);
            
        } else if (command == "trapezoid") {
            T center_x, center_y, top_base, bottom_base, height;
            std::cout << "Enter center (x y), top_base, bottom_base, height: ";
            std::cin >> center_x >> center_y >> top_base >> bottom_base >> height;
            
            Point<T> center(center_x, center_y);
            auto trapezoid = std::make_shared<Trapezoid<T>>(center, top_base, bottom_base, height);
            figure_array.pushBack(trapezoid);
            
        } else if (command == "rhombus") {
            T center_x, center_y, diagonal1, diagonal2;
            std::cout << "Enter center (x y) and diagonals (diagonal1 diagonal2): ";
            std::cin >> center_x >> center_y >> diagonal1 >> diagonal2;
            
            Point<T> center(center_x, center_y);
            auto rhombus = std::make_shared<Rhombus<T>>(center, diagonal1, diagonal2);
            figure_array.pushBack(rhombus);
            
        } else if (command == "print") {
            std::cout << "\nAll figures:" << std::endl;
            for (size_t i = 0; i < figure_array.size(); ++i) {
                std::cout << "Figure " << i << ": ";
                printFigureInfo(*figure_array[i]);
            }
            std::cout << "Total area: " << calculateTotalArea(figure_array) << std::endl;
            
        } else if (command == "delete") {
            size_t index;
            std::cout << "Enter index to delete: ";
            std::cin >> index;
            
            if (index < figure_array.size()) {
                figure_array.removeAt(index);
                std::cout << "Figure at index " << index << " deleted." << std::endl;
            } else {
                std::cout << "Invalid index." << std::endl;
            }
            
        } else {
            std::cout << "Unknown command. Use: rectangle, trapezoid, rhombus, print, delete, quit" << std::endl;
        }
        
        std::cout << "\nEnter next command: ";
    }
}

void demonstrateArrayWithBaseType() {
    std::cout << "\n=== Demonstrating Array with std::shared_ptr<Figure<int>> ===" << std::endl;
    
    Array<std::shared_ptr<Figure<int>>> base_array;
    
    Point<int> center1(0, 0);
    auto rect1 = std::make_shared<Rectangle<int>>(center1, 10, 8);
    base_array.pushBack(rect1);
    
    Point<int> center2(5, 5);
    auto rhomb1 = std::make_shared<Rhombus<int>>(center2, 6, 8);
    base_array.pushBack(rhomb1);
    
    std::cout << "Base array size: " << base_array.size() << std::endl;
    for (size_t i = 0; i < base_array.size(); ++i) {
        std::cout << "Element " << i << ": ";
        printFigureInfo(*base_array[i]);
    }
}

void demonstrateArrayWithDerivedType() {
    std::cout << "\n=== Demonstrating Array with Square<int> ===" << std::endl;
    
    Array<Rectangle<int>> derived_array;
    
    Point<int> center1(0, 0);
    Rectangle<int> square1(center1, 5, 5);
    derived_array.pushBack(square1);
    
    Point<int> center2(10, 10);
    Rectangle<int> square2(center2, 7, 7);
    derived_array.pushBack(square2);
    
    std::cout << "Derived array size: " << derived_array.size() << std::endl;
    for (size_t i = 0; i < derived_array.size(); ++i) {
        std::cout << "Element " << i << ": ";
        printFigureInfo(derived_array[i]);
    }
}

int main() {
    std::cout << "=== Figure Management System ===" << std::endl;
    std::cout << "Choose data type (int/double): ";
    
    std::string type_choice;
    std::cin >> type_choice;
    
    if (type_choice == "int") {
        processFigures<int>();
    } else if (type_choice == "double") {
        processFigures<double>();
    } else {
        std::cout << "Invalid type, using int by default." << std::endl;
        processFigures<int>();
    }
    
    demonstrateArrayWithBaseType();
    demonstrateArrayWithDerivedType();
    
    return 0;
}

