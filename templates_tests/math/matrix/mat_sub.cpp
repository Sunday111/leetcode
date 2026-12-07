#include "math/matrix/mat_sub.hpp"

#include <gtest/gtest.h>

TEST(Matrix, Sub)
{
    constexpr Mat<int, 2> a{{{1, -1}, {3, 3}}}, b{{{2, 2}, {4, 1}}};
    EXPECT_EQ(a - b, (Mat<int, 2>{{{-1, -3}, {-1, 2}}}));
}
