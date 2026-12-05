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
            const auto cleared = clear_bit(all, i);
            const auto repeated = clear_bit(rest, i);
            const auto last = clear_bit(bit, i, true);
            const auto disabled = clear_bit(bit, i, false);
            if (cleared.word != rest || !cleared.changed ||
                repeated.word != rest || repeated.changed || last.word != 0 ||
                !last.changed || disabled.word != bit || disabled.changed)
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
