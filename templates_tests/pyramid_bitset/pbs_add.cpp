#include "pyramid_bitset/pbs_add.hpp"

#include "pbs_test_support.hpp"

template <typename B>
class PbsAddTest : public PbsTest<B>
{
};
TYPED_TEST_SUITE(PbsAddTest, PbsTypes);

TYPED_TEST(PbsAddTest, Operations)
{
    for (u32 step = 0; step != 256; ++step)
    {
        const auto v = this->sample(step);
        EXPECT_EQ(pbs_add(this->bits, v), !this->expected[v]);
        this->expected[v] = true;
        EXPECT_FALSE(pbs_add(this->bits, v));
    }
    this->expect_valid();
}

TYPED_TEST(PbsAddTest, ConditionalInsert)
{
    for (u32 step = 0; step != 256; ++step)
    {
        const auto v = this->sample(step);
        const bool enabled = step % 3 != 0;
        EXPECT_EQ(
            pbs_add(this->bits, v, enabled),
            enabled && !this->expected[v]);
        this->expected[v] |= enabled;
    }
    this->expect_valid();
}

TYPED_TEST(PbsAddTest, ConditionalReturnAndState)
{
    const auto v = this->sample(1);
    for (bool present : {false, true})
    {
        for (bool enabled : {false, true})
        {
            this->expected[0] = true;
            this->expected[v] = present;
            this->rebuild();

            EXPECT_EQ(pbs_add(this->bits, v, enabled), enabled && !present);
            this->expected[v] = present || enabled;
            this->expect_valid();
            EXPECT_FALSE(pbs_add(this->bits, v, enabled));
            this->expect_valid();
        }
    }
}
