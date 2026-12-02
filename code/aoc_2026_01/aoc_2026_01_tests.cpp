#include <gtest/gtest.h>

#include "aoc_2026_01.hpp"
#include "input.hpp"

TEST(taoc_2026_01, Example)
{
    auto result = Solution{}.run(example_input);
    ASSERT_EQ(result, 186276);
}

TEST(taoc_2026_01, Full)
{
    auto result = Solution{}.run(full_input);
    ASSERT_EQ(result, 689672100);
}
