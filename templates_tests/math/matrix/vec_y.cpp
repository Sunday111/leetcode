#include "math/matrix/vec_y.hpp"

#include <gtest/gtest.h>

TEST(Matrix, CoordinateY)
{
    Mat column{1, 2, 3};
    Mat<int, 1, 3> row{1, 2, 3};
    vec_y(row) = vec_y(column) = 7;
    EXPECT_EQ(row.rows[0][1], 7);
    EXPECT_EQ(column.rows[1][0], 7);
    constexpr Mat<int, 1, 2> shortest{1, 2};
    static_assert(vec_y(shortest) == 2);
}
