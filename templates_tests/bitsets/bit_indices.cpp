#include "bitsets/bit_indices.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <ranges>

#include "integral_aliases.hpp"

static_assert(std::ranges::view<BitIndices<u32>>);
static_assert(std::ranges::input_range<const BitIndices<u32>>);
static_assert(std::ranges::equal(BitIndices{0b10110u}, std::array{1u, 2u, 4u}));

TEST(Bitsets, BitIndices)
{
    auto check = []<typename Word>
    {
        constexpr u32 width = sizeof(Word) * 8;
        constexpr Word high = Word{1} << (width - 1);
        constexpr BitIndices sparse{static_cast<Word>(high | 5)};
        constexpr std::array expected{0u, 2u, width - 1};
        EXPECT_EQ(std::ranges::distance(BitIndices{Word{}}), 0);
        EXPECT_TRUE(
            std::ranges::equal(BitIndices{high}, std::array{width - 1}));
        EXPECT_TRUE(std::ranges::equal(sparse, expected));
        auto it = sparse.begin();
        it++;
        EXPECT_EQ(*it, 2u);
        EXPECT_TRUE(std::ranges::equal(sparse, expected));
        EXPECT_TRUE(
            std::ranges::equal(
                BitIndices{static_cast<Word>(~Word{})},
                std::views::iota(0u, width)));
    };
    check.operator()<u8>();
    check.operator()<u16>();
    check.operator()<u32>();
    check.operator()<u64>();
    check.operator()<u128>();
}
