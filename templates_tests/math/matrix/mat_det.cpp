#include "math/matrix/mat_det.hpp"

#include <gtest/gtest.h>

TEST(Matrix, Determinant)
{
    EXPECT_EQ(mat_det(Mat<int, 2>{{{1, 2}, {3, 4}}}), -2);
    EXPECT_EQ(mat_det(Mat<int, 3>{{{1, 2, 3}, {4, 5, 6}, {7, 8, 10}}}), -3);
    EXPECT_EQ(mat_det(Mat<int, 3>{}), 0);
}
