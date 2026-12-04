#include <gtest/gtest.h>

#include "aoc_2026_04.hpp"
#include "input.hpp"

TEST(taoc_2026_04, part1)
{
    EXPECT_EQ(solution("o??v???y"), 5);
    EXPECT_EQ(solution("??bg?v??"), 4);
    EXPECT_EQ(solution("??b?????"), 1);

    u32 s = 0;
    for (auto line : full_input_part_1)
    {
        s += solution(line);
    }

    ASSERT_EQ(s, 8066);
}

TEST(taoc_2026_04, part2)
{
    ASSERT_EQ(solution(get_full_input_part_2()), 1959);
}
