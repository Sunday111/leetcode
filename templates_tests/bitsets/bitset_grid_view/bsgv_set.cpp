#include "bitsets/bitset_grid_view/bsgv_set.hpp"

#include <gtest/gtest.h>

TEST(BitsetGridView, Set)
{
    u16 words[]{0, 0x8000};
    BitsetGridView<u16, 21> fixed{{words}, 7};
    BitsetGridView dynamic{BitsetView{words, 21}, 7};
    EXPECT_TRUE(bsgv_set<true>(fixed, 2, 1).changed);
    EXPECT_EQ(words[0], 0x8000);
    EXPECT_FALSE(bsgv_set<true>(dynamic, 2, 1).changed);
    EXPECT_FALSE(bsgv_set<true>(dynamic, 2, 2, false).changed);
    const auto [word, changed] = bsgv_set<true>(dynamic, 2, 2);
    EXPECT_TRUE(changed);
    EXPECT_EQ(word, 0x8001);
    EXPECT_TRUE(bsgv_set<false>(fixed, 2, 2).changed);
    EXPECT_EQ(words[1], 0x8000);
}
