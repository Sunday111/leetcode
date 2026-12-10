#include <gtest/gtest.h>

#include "aoc_2026_09.hpp"
#include "input.hpp"

inline static constexpr std::string_view example_input = R"(
...#..
......
F...F.
L..7..
......
...#..
)";

TEST(taoc_2026_09, part1)
{
    ASSERT_EQ(part1(example_input), 290521);
    ASSERT_EQ(part1(full_input), 7954081123);
}

TEST(taoc_2026_09, part2)
{
    ASSERT_EQ(part2(example_input), 662985);
    ASSERT_EQ(part2(full_input), 8755180881);
}
