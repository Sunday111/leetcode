#include "pbs_test_support.hpp"
#include "pyramid_bitset/pbs_remove.hpp"

template <typename B>
class PbsRemoveTest : public PbsTest<B>
{
};
TYPED_TEST_SUITE(PbsRemoveTest, PbsTypes);

TYPED_TEST(PbsRemoveTest, Operations)
{
    for (auto& bit : this->expected) bit = true;
    this->rebuild();
    for (u32 step = 0; step != 256; ++step)
    {
        const auto v = this->sample(step);
        EXPECT_EQ(pbs_remove(this->bits, v), this->expected[v]);
        this->expected[v] = false;
        EXPECT_FALSE(pbs_remove(this->bits, v));
    }
    this->expect_valid();
    for (u32 i = 0; i != this->capacity; ++i)
    {
        pbs_remove(this->bits, i & this->index_mask);
        this->expected[i] = false;
    }
    this->expect_valid();
}

TYPED_TEST(PbsRemoveTest, ConditionalReturnAndState)
{
    const auto v = this->sample(1);
    for (bool present : {false, true})
    {
        for (bool enabled : {false, true})
        {
            this->expected[0] = true;
            this->expected[v] = present;
            this->rebuild();

            EXPECT_EQ(pbs_remove(this->bits, v, enabled), enabled && present);
            this->expected[v] = present && !enabled;
            this->expect_valid();
            EXPECT_FALSE(pbs_remove(this->bits, v, enabled));
            this->expect_valid();
        }
    }
}
