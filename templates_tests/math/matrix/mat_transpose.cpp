#include "math/matrix/mat_transpose.hpp"

#include <gtest/gtest.h>

#include "math/matrix/mat_to_string.hpp"

TEST(Matrix, Transpose)
{
    constexpr Mat<int, 2, 3> m{{{1, 2, 3}, {4, 5, 6}}};
    EXPECT_EQ(
        mat_to_string(mat_transpose(m)),
        mat_to_string(Mat<int, 3, 2>{{{1, 4}, {2, 5}, {3, 6}}}));
    EXPECT_EQ(mat_to_string(mat_transpose(mat_transpose(m))), mat_to_string(m));
    EXPECT_EQ(mat_to_string(mat_transpose(Mat{7})), mat_to_string(Mat{7}));
}
