#include "math/matrix/mat_div.hpp"

#include <gtest/gtest.h>

TEST(Matrix, Divide)
{
    constexpr Mat<int, 2, 2> a{{{-6, 1}, {0, 5}}};
    EXPECT_EQ(a / 2, (Mat<int, 2>{{{-3, 0}, {0, 2}}}));
}
