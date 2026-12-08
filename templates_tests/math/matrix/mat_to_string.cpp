#include "math/matrix/mat_to_string.hpp"

#include <gtest/gtest.h>

TEST(Matrix, ToString)
{
    constexpr Mat<int, 2, 3> m{{{1, 2, 3}, {4, 5, -6}}};
    EXPECT_EQ(mat_to_string(m), "[[1, 2, 3], [4, 5, -6]]");
    EXPECT_EQ(mat_to_string(Mat{1, 2}), "[[1], [2]]");
    EXPECT_EQ(mat_to_string(Mat<int, 1, 2>{1, 2}), "[[1, 2]]");
}
