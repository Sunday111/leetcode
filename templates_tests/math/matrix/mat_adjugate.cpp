#include "math/matrix/mat_adjugate.hpp"

#include <gtest/gtest.h>

#include "math/matrix/mat_mul.hpp"
#include "math/matrix/mat_to_string.hpp"

TEST(Matrix, Adjugate)
{
    constexpr Mat<int, 2> a{{{1, 2}, {3, 4}}};
    EXPECT_EQ(
        mat_to_string(mat_adjugate(a)),
        mat_to_string(Mat<int, 2>{{{4, -2}, {-3, 1}}}));
    constexpr Mat<int, 3> b{{{1, 2, 3}, {4, 5, 6}, {7, 8, 10}}};
    constexpr Mat<int, 3> scaled_identity{{{-3, 0, 0}, {0, -3, 0}, {0, 0, -3}}};
    EXPECT_EQ(
        mat_to_string(mat_mul(b, mat_adjugate(b))),
        mat_to_string(scaled_identity));
    EXPECT_EQ(
        mat_to_string(mat_mul(mat_adjugate(b), b)),
        mat_to_string(scaled_identity));
}
