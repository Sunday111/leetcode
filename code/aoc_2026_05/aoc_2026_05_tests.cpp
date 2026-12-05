#include <gtest/gtest.h>

#include "aoc_2026_05.hpp"

TEST(taoc_2026_05, Part1)
{
    ASSERT_EQ(part1("[9] [*9] [/2] [1->9] [oct] [bksp]"), 4268);
    ASSERT_EQ(
        part1("[5] [*7] [*6] [1->9] [oct] [bksp] [9] [/2] [0->8]"),
        26904);
}
TEST(taoc_2026_05, Part2)
{
    ASSERT_EQ(part2("[9] [*9] [/2] [1->9] [oct] [bksp]"), 35332647);
    ASSERT_EQ(
        part2("[5] [*7] [*6] [1->9] [oct] [bksp] [9] [/2] [0->8]"),
        43594368);
}
