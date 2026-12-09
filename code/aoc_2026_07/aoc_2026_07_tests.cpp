#include <gtest/gtest.h>

#include "aoc_2026_07_equations.hpp"
#include "aoc_2026_07_matrices.hpp"
#include "input.hpp"
#include "math/matrix/mat_to_string.hpp"

inline static constexpr std::string_view p1example = R"(
A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B
)";

TEST(taoc_2026_07, part1_sparse)
{
    Vec2i p1exampleresult{10185, 13797};
    EXPECT_EQ(
        mat_to_string(solve_sparse(p1example, "SHOVEL")),
        mat_to_string(p1exampleresult));
    Vec2i p1result{13048, 18671};
    EXPECT_EQ(
        mat_to_string(solve_sparse(full_input, "SHOVEL")),
        mat_to_string(p1result));
}

TEST(taoc_2026_07, part1_dense)
{
    Vec2i p1exampleresult{10185, 13797};
    EXPECT_EQ(
        mat_to_string(solve_dense(p1example, "SHOVEL")),
        mat_to_string(p1exampleresult));
    Vec2i p1result{13048, 18671};
    EXPECT_EQ(
        mat_to_string(solve_dense(full_input, "SHOVEL")),
        mat_to_string(p1result));
}

TEST(taoc_2026_07, part2_spase)
{
    Vec2i p2result{13565, 13915};
    EXPECT_EQ(
        mat_to_string(solve_sparse(full_input, "X")),
        mat_to_string(p2result));
}

TEST(taoc_2026_07, part2_dense)
{
    Vec2i p2result{13565, 13915};
    EXPECT_EQ(
        mat_to_string(solve_dense(full_input, "X")),
        mat_to_string(p2result));
}
