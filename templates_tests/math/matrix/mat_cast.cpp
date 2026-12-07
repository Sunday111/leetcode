#include "math/matrix/mat_cast.hpp"

#include <gtest/gtest.h>

TEST(Matrix, Cast)
{
    constexpr Mat<double, 2, 2> m{{{1.5, -2.5}, {0, 3}}};
    EXPECT_EQ(mat_cast<int>(m), (Mat<int, 2>{{{1, -2}, {0, 3}}}));
}
