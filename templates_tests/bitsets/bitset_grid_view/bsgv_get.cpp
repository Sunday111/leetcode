#include "bitsets/bitset_grid_view/bsgv_get.hpp"

#include <gtest/gtest.h>

TEST(BitsetGridView, Get)
{
    static constexpr u8 words[]{0x80, 0x01};
    constexpr BitsetGridView<const u8, 15> fixed{{words}, 5};
    constexpr BitsetGridView<const u8> dynamic{{words, 15}, 5};
    for (u32 y = 0; y != 3; ++y)
    {
        for (u32 x = 0; x != 5; ++x)
        {
            const bool expected = y == 1 && (x == 2 || x == 3);
            EXPECT_EQ(bsgv_get(fixed, y, x), expected);
            EXPECT_EQ(bsgv_get(dynamic, y, x), expected);
        }
    }
}
