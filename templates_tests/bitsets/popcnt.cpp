#include "bitsets/popcnt.hpp"

#include <gtest/gtest.h>

#include <concepts>

#include "integral_aliases.hpp"

static_assert(BitsetWord<const unsigned int>);
static_assert(!BitsetWord<bool>);
static_assert(!BitsetWord<int>);
static_assert(!BitsetWord<char16_t>);

TEST(Bitsets, Popcnt)
{
    auto check = []<typename Word>
    {
        constexpr Word all = static_cast<Word>(~Word{});
        constexpr u32 width = sizeof(Word) * 8;
        static_assert(std::same_as<decltype(popcnt(all)), u32>);
        static_assert(popcnt(Word{0}) == 0);
        static_assert(popcnt(all) == width);
        static_assert(popcnt(static_cast<Word>(all / 3)) == width / 2);
        EXPECT_EQ(popcnt(static_cast<Word>(Word{1} << (width - 1))), 1u);
    };
    check.operator()<unsigned char>();
    check.operator()<unsigned short>();
    check.operator()<unsigned int>();
    check.operator()<unsigned long long>();
}
