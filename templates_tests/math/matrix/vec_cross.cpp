#include "math/matrix/vec_cross.hpp"

#include <gtest/gtest.h>

TEST(Matrix, Cross)
{
    EXPECT_EQ(vec_cross(Mat{2, 3}, Mat{4, 5}), -2);
    EXPECT_EQ(vec_cross(Mat{1, 0, 0}, Mat{0, 1, 0}), (Mat{0, 0, 1}));
    constexpr Mat<int, 1, 3> x{1, 2, 3}, y{2, 3, 4};
    EXPECT_EQ(vec_cross(y, x), (Mat<int, 1, 3>{1, -2, 1}));
}
