#include <gtest/gtest.h>

#include "aoc_2026_06.hpp"
#include "input.hpp"
#include "math/matrix/mat_to_string.hpp"

TEST(taoc_2026_06, part1)
{
    EXPECT_EQ(part1(example_input), 6);
    EXPECT_EQ(part1(full_input), 930);
}

TEST(taoc_2026_06, part2)
{
    EXPECT_EQ(mat_to_string(part2(full_input)), mat_to_string(Mat{32, 44, 1}));
}
