#include <gtest/gtest.h>

#include "aoc_2026_01.hpp"
#include "input.hpp"

TEST(taoc_2026_01, Part1)
{
    auto f = run<std::greater<>>;
    ASSERT_EQ(f(example_input), 186276);
    ASSERT_EQ(f(full_input), 689672100);
}

TEST(taoc_2026_01, Part2)
{
    auto f = run<std::less<>>;
    ASSERT_EQ(f(example_input), 193050);
    ASSERT_EQ(f(full_input), 157068288);
}
