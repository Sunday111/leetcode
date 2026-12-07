#include "math/matrix/vec_z.hpp"

#include <gtest/gtest.h>

TEST(Matrix, CoordinateZ)
{
    Mat column{1, 2, 3};
    Mat<int, 1, 3> row{1, 2, 3};
    vec_z(row) = vec_z(column) = 7;
    EXPECT_EQ(row.rows[0][2], 7);
    EXPECT_EQ(column.rows[2][0], 7);
    constexpr Mat<int, 1, 3> shortest{1, 2, 3};
    static_assert(vec_z(shortest) == 3);
}
