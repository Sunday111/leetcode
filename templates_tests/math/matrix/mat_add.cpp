#include "math/matrix/mat_add.hpp"

#include <gtest/gtest.h>

TEST(Matrix, Add)
{
    constexpr Mat<int, 2> a{{{1, -1}, {3, 3}}}, b{{{2, 2}, {4, 1}}};
    EXPECT_EQ(a + b, (Mat<int, 2>{{{3, 1}, {7, 4}}}));
}
