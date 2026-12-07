#include "math/matrix/matrix.hpp"

#include <gtest/gtest.h>

TEST(Matrix, StorageAndComparison)
{
    constexpr Mat<int, 2, 3> a{{{0, 1, 2}, {3, 4, -1}}};
    constexpr Mat<int, 2, 3> c{{{0, 1, 2}, {3, 4, 0}}};
    static_assert(sizeof(a) == sizeof(int) * 6);
    EXPECT_LT(a, c);
}
