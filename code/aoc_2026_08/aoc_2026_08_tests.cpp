#include <gtest/gtest.h>

#include "aoc_2026_08.hpp"

static constexpr std::string_view example_seed = "abcde";
static constexpr std::string_view seed = "mrsnwqfb";

TEST(taoc_2026_08, part1)
{
    ASSERT_EQ(gen_pass<example_seed>(60, 8), "dceacbed");
    ASSERT_EQ(gen_pass<seed>(1631, 16), "swnsfqwnmbfqwrwn");
}
TEST(taoc_2026_08, part2)
{
    constexpr u64 o = 100000000000000;
    ASSERT_EQ(gen_pass<example_seed>(o + 60, 8), "edebcaac");
    ASSERT_EQ(gen_pass<seed>(o + 1631, 16), "smbwqfsnrsmbfqnw");
}
