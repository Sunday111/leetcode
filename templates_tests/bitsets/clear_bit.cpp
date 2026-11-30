#include "bitsets/clear_bit.hpp"

#include <gtest/gtest.h>

#include <limits>

#include "integral_aliases.hpp"

TEST(Bitsets, ClearBit)
{
    constexpr auto check = []<typename Word>
    {
        constexpr Word all = std::numeric_limits<Word>::max();
        for (std::size_t i = 0; i != std::numeric_limits<Word>::digits; ++i)
        {
            const Word bit = static_cast<Word>(Word{1} << i);
            const Word rest = static_cast<Word>(all ^ bit);
            if (clear_bit(all, i) != rest || clear_bit(rest, i) != rest ||
                clear_bit(bit, i, true) != 0 || clear_bit(bit, i, false) != bit)
            {
                return false;
            }
        }
        return true;
    };
    static_assert(
        check.operator()<u8>() && check.operator()<u16>() &&
        check.operator()<u32>() && check.operator()<u64>() &&
        check.operator()<u128>());
}
