#include "math/matrix/vec_dot.hpp"

#include <gtest/gtest.h>

TEST(Matrix, Dot)
{
    EXPECT_EQ(vec_dot(Mat{1, 2, 3, 4}, Mat{2, -1, 0, 3}), 12);
    EXPECT_EQ(vec_dot(Mat<int, 1, 2>{2, 3}, Mat<int, 1, 2>{3, -2}), 0);
    EXPECT_EQ(vec_dot(Mat{3}, Mat{-2}), -6);
}
