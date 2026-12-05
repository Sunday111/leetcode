#include <gtest/gtest.h>

#include <cstdint>

#include "bitsets/assign_bits.hpp"

TEST(Bitsets, AssignBits)
{
    static_assert(assign_bits<true>(0xA0u, 0x0Fu).word == 0xAFu);
    static_assert(assign_bits<false>(0xAFu, 0x0Fu).word == 0xA0u);
    for (unsigned word = 0; word != 256; ++word)
    {
        for (unsigned mask = 0; mask != 256; ++mask)
        {
            const auto w = static_cast<std::uint8_t>(word);
            const auto m = static_cast<std::uint8_t>(mask);
            const auto set = assign_bits<true>(w, m);
            EXPECT_EQ(set.word, word | mask);
            EXPECT_EQ(set.changed, (mask & ~word) != 0);
            const auto cleared = assign_bits<false>(w, m);
            EXPECT_EQ(cleared.word, word & ~mask);
            EXPECT_EQ(cleared.changed, (mask & word) != 0);
        }
    }
}
