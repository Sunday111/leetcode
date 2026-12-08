#include "math/matrix/mat_add.hpp"

#include <gtest/gtest.h>

#include "math/matrix/mat_to_string.hpp"

TEST(Matrix, Add)
{
    constexpr Mat<int, 2> a{{{1, -1}, {3, 3}}}, b{{{2, 2}, {4, 1}}};
    EXPECT_EQ(
        mat_to_string(a + b),
        mat_to_string(Mat<int, 2>{{{3, 1}, {7, 4}}}));
}
