#include <gtest/gtest.h>
#include "Point.h"
#include "Figure.h"
#include "Rectangle.h"
#include "Trapezoid.h"
#include "Rhombus.h"
#include "Array.h"
#include <memory>

TEST(PointTest, BasicOperations) {
    Point<int> point1(3, 4);
    Point<int> point2;
    EXPECT_EQ(point2.getX(), 0);
    EXPECT_EQ(point2.getY(), 0);
    
    point2 = point1;
    EXPECT_EQ(point2.getX(), 3);
    EXPECT_EQ(point2.getY(), 4);
    
    Point<int> point3(point1);
    EXPECT_TRUE(point1 == point3);
    EXPECT_FALSE(point1 == Point<int>(5, 6));
    
    EXPECT_NEAR(Point<int>(0, 0).distanceTo(Point<int>(3, 4)), 5.0, 0.001);
}

TEST(RectangleTest, BasicOperations) {
    Point<int> center(0, 0);
    Rectangle<int> rect(center, 10, 8);
    
    EXPECT_EQ(rect.getVertexCount(), 4);
    EXPECT_NEAR(rect.getArea(), 80.0, 0.001);
    EXPECT_NEAR(static_cast<double>(rect), 80.0, 0.001);
    
    Point<int> center2 = rect.getGeometricCenter();
    EXPECT_EQ(center2.getX(), 0);
    EXPECT_EQ(center2.getY(), 0);
    
    Rectangle<int> copy(rect);
    EXPECT_TRUE(rect == copy);
}

TEST(TrapezoidTest, BasicOperations) {
    Point<int> center(0, 0);
    Trapezoid<int> trap(center, 4, 8, 6);
    
    EXPECT_EQ(trap.getVertexCount(), 4);
    EXPECT_NEAR(trap.getArea(), 36.0, 0.001);
    
    Trapezoid<int> copy(trap);
    EXPECT_EQ(copy.getArea(), trap.getArea());
}

TEST(RhombusTest, BasicOperations) {
    Point<int> center(0, 0);
    Rhombus<int> rhomb(center, 6, 8);
    
    EXPECT_EQ(rhomb.getVertexCount(), 4);
    EXPECT_NEAR(rhomb.getArea(), 24.0, 0.001);
    
    Rhombus<int> copy(rhomb);
    EXPECT_EQ(copy.getArea(), rhomb.getArea());
}

TEST(ArrayTest, BasicOperations) {
    Array<int> arr;
    EXPECT_TRUE(arr.empty());
    
    arr.pushBack(1);
    arr.pushBack(2);
    arr.pushBack(3);
    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[2], 3);
    
    arr.removeAt(1);
    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[1], 3);
    
    EXPECT_THROW(arr.removeAt(10), std::out_of_range);
}

TEST(ArrayTest, CopyAndMove) {
    Array<int> original;
    original.pushBack(10);
    original.pushBack(20);
    
    Array<int> copy(original);
    EXPECT_EQ(copy.size(), 2);
    EXPECT_EQ(copy[0], 10);
    
    Array<int> moved(std::move(original));
    EXPECT_EQ(moved.size(), 2);
    EXPECT_EQ(original.size(), 0);
}

TEST(ArrayTest, WithFigures) {
    Array<std::shared_ptr<Figure<int>>> figures;
    Point<int> center(0, 0);
    auto rect = std::make_shared<Rectangle<int>>(center, 10, 8);
    figures.pushBack(rect);
    
    EXPECT_EQ(figures.size(), 1);
    EXPECT_NEAR(figures[0]->getArea(), 80.0, 0.001);
}

