#include <gtest/gtest.h>

#include "aoc_2026_02.hpp"
#include "input.hpp"

TEST(taoc_2026_02, Example)
{
    auto result = Solution{}.run(example_input);
    ASSERT_EQ(result, 193050);
}

TEST(taoc_2026_02, Full)
{
    auto result = Solution{}.run(full_input);
    ASSERT_EQ(result, 157068288);
}
