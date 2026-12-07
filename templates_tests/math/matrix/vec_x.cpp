#include "math/matrix/vec_x.hpp"

#include <gtest/gtest.h>

TEST(Matrix, CoordinateX)
{
    Mat column{1, 2, 3};
    Mat<int, 1, 3> row{1, 2, 3};
    vec_x(row) = vec_x(column) = 7;
    EXPECT_EQ(row.rows[0][0], 7);
    EXPECT_EQ(column.rows[0][0], 7);
    constexpr Mat<int, 1, 1> shortest{1};
    static_assert(vec_x(shortest) == 1);
}
