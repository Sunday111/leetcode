#include "bitsets/pack.hpp"

#include <gtest/gtest.h>

#include <limits>
#include <tuple>

#include "integral_aliases.hpp"

template <typename Word, u32... Bits>
concept CanPack = requires { pack<Word, Bits...>(Bits...); };

static_assert(!CanPack<u8>);
static_assert(!CanPack<u8, 0, 8>);
static_assert(!CanPack<u8, 5, 4>);
static_assert(!CanPack<bool, 1>);
static_assert(!CanPack<int, 16>);

TEST(Bitsets, Pack)
{
    constexpr auto p = pack<u64, 8, 16, 40>(0xAB, 0xCDEFu, 0x123456789Aull);
    static_assert(sizeof(p) == sizeof(u64));
    static_assert(std::tuple_size_v<decltype(p)> == 3);
    static_assert(p.value == 0x123456789ACDEFABull);
    static_assert(get<1>(p) == 0xCDEF);
    const auto& [a, b, c] = p;
    EXPECT_EQ(a, 0xABu);
    EXPECT_EQ(b, 0xCDEFu);
    EXPECT_EQ(c, 0x123456789Aull);
}

TEST(Bitsets, PackByte)
{
    for (u32 i = 0; i != 256; ++i)
    {
        auto [a, b, c] = Packed<u8, 3, 1, 4>{static_cast<u8>(i)};
        EXPECT_EQ(a, i & 7);
        EXPECT_EQ(b, (i >> 3) & 1);
        EXPECT_EQ(c, i >> 4);
        EXPECT_EQ((pack<u8, 3, 1, 4>(a, b, c).value), i);
    }
}

TEST(Bitsets, PackTruncation)
{
    constexpr auto p = pack<u16, 3, 5, 1>(0xFF, 0x20, true);
    static_assert(p.value == 0x107);
    auto [a, b, c] = p;
    EXPECT_EQ(a, 7);
    EXPECT_EQ(b, 0);
    EXPECT_EQ(c, 1);
}

TEST(Bitsets, PackFullWidth)
{
    constexpr auto check = []<typename Word>
    {
        constexpr auto max = std::numeric_limits<Word>::max();
        constexpr auto p = pack<Word, std::numeric_limits<Word>::digits>(max);
        static_assert(p.value == max);
        auto [value] = p;
        EXPECT_EQ(value, max);
    };
    check.operator()<u8>();
    check.operator()<u16>();
    check.operator()<u32>();
    check.operator()<u64>();
}
