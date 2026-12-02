#include "swp.hpp"

#include <gtest/gtest.h>

#include <limits>

TEST(Utilities, Swap)
{
    constexpr auto check = []<typename Int>
    {
        constexpr Int low = std::numeric_limits<Int>::lowest();
        constexpr Int high = std::numeric_limits<Int>::max();
        Int a = low, b = high;
        swp(a, b);
        if (a != high || b != low) return false;
        swp(a, b, false);
        if (a != high || b != low) return false;
        swp(a, b, true);
        swp(b, b);
        return a == low && b == high;
    };
    static_assert(
        check.operator()<int>() && check.operator()<unsigned>() &&
        check.operator()<unsigned char>() && check.operator()<bool>());
}
