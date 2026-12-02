#include <gtest/gtest.h>

#include "aoc_2026_02.hpp"
#include "input.hpp"

TEST(taoc_2026_02, Part1)
{
    EXPECT_EQ(part1("obbvb"), 16);
    EXPECT_EQ(part1("roygbv"), 11);
    EXPECT_EQ(part1("vbgyor"), 30);
    EXPECT_EQ(part1("vvvvvv"), 35);
    EXPECT_EQ(part1(my_input), 3625);
}
TEST(taoc_2026_02, Part2)
{
    EXPECT_EQ(part1(part2("rybryb")), 32);
    EXPECT_EQ(part1(part2("vrvbvg")), 33);
    EXPECT_EQ(part1(part2("groovyyoyo")), 55);
    EXPECT_EQ(part1(part2("roygbvroygbvroygbv")), 103);
    EXPECT_EQ(part1(part2(my_input)), 6007);
}
