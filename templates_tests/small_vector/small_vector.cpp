#include "small_vector/small_vector.hpp"

#include <gtest/gtest.h>

#include <unordered_set>

#include "small_vector/small_vector_hasher.hpp"
#include "small_vector/sv_equal.hpp"
#include "small_vector/sv_push.hpp"

TEST(SmallVector, EmptyAndFull)
{
    constexpr SmallVector<u32, 0> empty{};
    static_assert(empty.count == 0);

    SmallVector<u32, 2> values;
    sv_push(values, 7);
    sv_push(values, 9);
    auto copy = values;
    copy.values[0] = 9;
    EXPECT_EQ(values.count, 2u);
    EXPECT_EQ(values.values[0], 7u);
    EXPECT_NE(values, copy);
}

TEST(SmallVector, HashKeys)
{
    using Key = SmallVector<u32, 2>;
    std::unordered_set<Key, SmallVectorHasher<u32>> keys;
    Key a;
    keys.insert(a);
    sv_push(a, 1);
    keys.insert(a);
    sv_push(a, 2);
    keys.insert(a);
    Key b;
    sv_push(b, 2);
    sv_push(b, 1);
    keys.insert(b);
    EXPECT_EQ(keys.size(), 4u);
    EXPECT_FALSE(keys.insert(a).second);
}

TEST(SmallVector, SizeAcrossByteBoundary)
{
    SmallVector<u32, 256> values;
    for (u32 i = 0; i != 256; ++i) sv_push(values, i);
    EXPECT_EQ(values.count, 256u);
    EXPECT_EQ(values.values[255], 255u);
}

TEST(SmallVector, CustomElementHash)
{
    struct Point
    {
        u32 x;
        bool operator==(const Point&) const = default;
    };
    struct Hash
    {
        u64 operator()(Point point) const { return point.x; }
    };
    using Key = SmallVector<Point, 3>;
    std::unordered_set<Key, SmallVectorHasher<Point, Hash>> keys;
    Key key;
    sv_push(key, {42});
    keys.insert(key);
    EXPECT_TRUE(keys.contains(key));
}
