#include "math/matrix/mat_mul.hpp"

#include <gtest/gtest.h>

TEST(Matrix, Multiply)
{
    constexpr Mat<int, 2, 3> a{{{1, 2, -3}, {4, 5, 6}}};
    constexpr Mat<int, 3, 2> b{{{1, 2}, {3, 4}, {5, 6}}};
    EXPECT_EQ(a * b, (Mat<int, 2>{{{-8, -8}, {49, 64}}}));
    EXPECT_EQ((a * Mat{1, 0, -1}), (Mat{4, -2}));
    EXPECT_EQ(a * -2, (Mat<int, 2, 3>{{{-2, -4, 6}, {-8, -10, -12}}}));
}
