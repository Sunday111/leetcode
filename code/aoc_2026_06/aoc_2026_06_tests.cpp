#include <gtest/gtest.h>

#include "aoc_2026_06.hpp"
#include "input.hpp"

TEST(taoc_2026_06, part1)
{
    EXPECT_EQ(part1(example_input), 6);
    EXPECT_EQ(part1(full_input), 930);
}

TEST(taoc_2026_06, part2)
{
    EXPECT_EQ(part2(full_input), (Mat{32, 44, 1}));
}
