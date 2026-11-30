#include "bitsets/pop_lsb.hpp"

#include <gtest/gtest.h>

#include <limits>

#include "integral_aliases.hpp"

TEST(Bitsets, PopLsb)
{
    constexpr auto check = []<typename Word>
    {
        if (pop_lsb(Word{}) != 0) return false;
        Word remaining = std::numeric_limits<Word>::max();
        for (int i = 0; i != std::numeric_limits<Word>::digits; ++i)
        {
            const Word bit = static_cast<Word>(Word{1} << i);
            const Word expected = static_cast<Word>(remaining ^ bit);
            if (pop_lsb(remaining, false) != remaining ||
                pop_lsb(remaining) != expected || pop_lsb(bit, true) != 0)
            {
                return false;
            }
            remaining = expected;
        }
        return remaining == 0;
    };
    static_assert(
        check.operator()<u8>() && check.operator()<u16>() &&
        check.operator()<u32>() && check.operator()<u64>() &&
        check.operator()<u128>());
}
