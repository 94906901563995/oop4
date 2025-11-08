#include <gtest/gtest.h>
#include <sstream>
#include <memory>

#include "../include/point.h"
#include "../include/array.h"
#include "../include/rhomb.h"
#include "../include/hexagon.h"
#include "../include/pentagon.h"
#include "../include/figure.h"

TEST(PointTest, BasicOperations) {
    Point<int> a(1, 2), b(3, 4);
    EXPECT_EQ(a.getX(), 1);
    EXPECT_EQ(a.getY(), 2);
    EXPECT_TRUE(a == Point<int>(1, 2));
    EXPECT_FALSE(a == b);
}

TEST(RhombusTest, AreaAndVertices) {
    Rhombus<double> rhomb(6.0, 8.0);
    EXPECT_DOUBLE_EQ(static_cast<double>(rhomb), 24.0);
    
    auto vertices = rhomb.getVertices();
    EXPECT_TRUE(vertices != nullptr);
    EXPECT_EQ(vertices[0].getX(), 3);
    EXPECT_EQ(vertices[0].getY(), 0);
}

TEST(PentagonTest, AreaAndClone) {
    Pentagon<double> pentagon(5.0);
    double expected_area = 0.25 * std::sqrt(5.0 * (5.0 + 2.0 * std::sqrt(5.0))) * 25.0;
    EXPECT_NEAR(static_cast<double>(pentagon), expected_area, 1e-10);
    
    auto clone = pentagon.clone();
    EXPECT_TRUE(clone->operator==(pentagon));
}

TEST(HexagonTest, AreaAndVertices) {
    Hexagon<double> hexagon(4.0);
    double expected_area = (3 * std::sqrt(3) / 2) * 16.0;
    EXPECT_NEAR(static_cast<double>(hexagon), expected_area, 1e-10);
    
    auto vertices = hexagon.getVertices();
    EXPECT_TRUE(vertices != nullptr);
    EXPECT_FALSE(vertices[0] == vertices[1]);
}

TEST(ArrayTest, BasicOperations) {
    Array<Figure<double>> array;
    
    array.add(std::make_shared<Rhombus<double>>(6.0, 8.0));
    array.add(std::make_shared<Hexagon<double>>(2.0));
    
    EXPECT_EQ(array.size(), 2);
    EXPECT_NEAR(array.totalArea(), 34.3923, 1e-4);
    
    array.remove(0);
    EXPECT_EQ(array.size(), 1);
}

TEST(ArrayTest, MoveAndPolymorphism) {
    Array<Figure<double>> source, target;
    
    source.add(std::make_shared<Rhombus<double>>(6.0, 8.0));
    source.add(std::make_shared<Pentagon<double>>(5.0));
    
    target.moveFrom(source);
    EXPECT_EQ(source.size(), 0);
    EXPECT_EQ(target.size(), 2);
    
    for (size_t i = 0; i < target.size(); ++i) {
        EXPECT_TRUE(target[i].area() > 0);
        EXPECT_TRUE(target[i].getVertices() != nullptr);
    }
}

TEST(SpecificArrayTest, TemplateInstantiation) {
    Array<Rhombus<int>> int_array;
    int_array.add(std::make_shared<Rhombus<int>>(3, 4));
    EXPECT_EQ(int_array.size(), 1);
    EXPECT_EQ(int_array[0].area(), 6);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}