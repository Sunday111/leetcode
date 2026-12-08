#include "math/matrix/mat_div.hpp"

#include <gtest/gtest.h>

#include "math/matrix/mat_to_string.hpp"

TEST(Matrix, Divide)
{
    constexpr Mat<int, 2, 2> a{{{-6, 1}, {0, 5}}};
    EXPECT_EQ(
        mat_to_string(a / 2),
        mat_to_string(Mat<int, 2>{{{-3, 0}, {0, 2}}}));
}
