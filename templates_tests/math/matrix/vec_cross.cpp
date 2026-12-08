#include "math/matrix/vec_cross.hpp"

#include <gtest/gtest.h>

#include "math/matrix/mat_to_string.hpp"

TEST(Matrix, Cross)
{
    EXPECT_EQ(vec_cross(Mat{2, 3}, Mat{4, 5}), -2);
    EXPECT_EQ(
        mat_to_string(vec_cross(Mat{1, 0, 0}, Mat{0, 1, 0})),
        mat_to_string(Mat{0, 0, 1}));
    constexpr Mat<int, 1, 3> x{1, 2, 3}, y{2, 3, 4};
    EXPECT_EQ(
        mat_to_string(vec_cross(y, x)),
        mat_to_string(Mat<int, 1, 3>{1, -2, 1}));
}
