#include "math/matrix/mat_transpose.hpp"

#include <gtest/gtest.h>

TEST(Matrix, Transpose)
{
    constexpr Mat<int, 2, 3> m{{{1, 2, 3}, {4, 5, 6}}};
    EXPECT_EQ(mat_transpose(m), (Mat<int, 3, 2>{{{1, 4}, {2, 5}, {3, 6}}}));
    EXPECT_EQ(mat_transpose(mat_transpose(m)), m);
    EXPECT_EQ(mat_transpose(Mat{7}), Mat{7});
}
