#include <array>
#include <vector>

#include "integral_aliases.hpp"
#include "pyramid_bitset/pbs_add.hpp"
#include "pyramid_bitset/pbs_is_empty.hpp"
#include "pyramid_bitset/pbs_make.hpp"
#include "pyramid_bitset/pbs_min.hpp"
#include "pyramid_bitset/pbs_remove.hpp"
#include "pyramid_bitset/pbs_required_buffer_words.hpp"
#include "runtime/sync_stdio.hpp"

class Solution
{
public:
    static constexpr u32 m = 100'000;
    inline static u16 f[m + 1];
    inline static u64 bs_words[pbs_required_buffer_words<m + 1>()]{};
    inline static auto bs = pbs_make<m + 1>(bs_words);
    template <bool big>
    static u32 impl(const std::vector<int>& nums) noexcept
    {
        u32 v = 0, g = 0, n = static_cast<u32>(nums.size());
        auto* __restrict__ data = reinterpret_cast<const u32*>(nums.data());
        for (u32 i = 0; i != n; ++i)
        {
            u32 x = std::min(data[i], m);
            // can overflow 16 bit counter?
            if constexpr (big)
            {
                // will overflow now?
                [[unlikely]]
                if (f[x] == 0xFFFFu)
                {
                    // remember number with overflown frequency
                    // there can only be one.
                    g = x;
                    f[x] = 0;
                }
            }
            ++f[x];
            pbs_add(bs, x);
        }
        while (!pbs_is_empty(bs))
        {
            u32 x = pbs_min(bs);
            pbs_remove(bs, x);
            u32 h = std::exchange(f[x], 0u);
            if constexpr (big)
            {
                [[unlikely]]
                if (g == x)
                {
                    h += (1u << 16);
                }
            }
            v += std::min(x - v, h);
        }
        return v;
    }
    static u32 maximumElementAfterDecrementingAndRearranging(
        const std::vector<int>& nums) noexcept
    {
        return std::array{&impl<0>, &impl<1>}[nums.size() >= (1ul << 16)](nums);
    }
};
