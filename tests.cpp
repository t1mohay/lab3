#include <stdexcept>

#include <gtest/gtest.h>

#include "Vector.hpp"

TEST(VectorTest, PushAndPopBack) {
    Vector<int> numbers;
    numbers.push_back(10);
    numbers.push_back(20);

    ASSERT_EQ(numbers.size(), 2u);
    EXPECT_EQ(numbers.back(), 20);

    numbers.pop_back();

    ASSERT_EQ(numbers.size(), 1u);
    EXPECT_EQ(numbers.back(), 10);
}

TEST(VectorTest, CopyHasIndependentElements) {
    Vector<int> original;
    original.push_back(10);

    Vector<int> copy = original;
    ASSERT_EQ(copy.size(), original.size());
    EXPECT_EQ(copy[0], 10);

    copy[0] = 20;

    EXPECT_EQ(original[0], 10);
    EXPECT_EQ(copy[0], 20);
}

TEST(VectorTest, AtRejectsOutOfRangeIndex) {
    Vector<int> numbers;
    numbers.push_back(10);

    EXPECT_EQ(numbers.at(0), 10);
    EXPECT_THROW(numbers.at(1), std::out_of_range);
}

TEST(VectorTest, ShrinkToFitReducesCapacity) {
    Vector<int> numbers;
    numbers.reserve(8);
    numbers.push_back(10);
    numbers.push_back(20);
    numbers.pop_back();
    ASSERT_EQ(numbers.capacity(), 8u);

    numbers.shrink_to_fit();

    ASSERT_EQ(numbers.size(), 1u);
    EXPECT_EQ(numbers.capacity(), 1u);
    EXPECT_EQ(numbers[0], 10);

    numbers.clear();
    numbers.shrink_to_fit();

    EXPECT_TRUE(numbers.empty());
    EXPECT_EQ(numbers.capacity(), 0u);
    numbers.push_back(30);
    EXPECT_EQ(numbers.at(0), 30);
}
