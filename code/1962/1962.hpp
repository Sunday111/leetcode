#include <vector>

#include "integral_aliases.hpp"
#include "pyramid_bitset/pbs_is_empty.hpp"
#include "pyramid_bitset/pbs_max.hpp"
#include "pyramid_bitset/pbs_set.hpp"
#include "pyramid_bitset/pyramid_bitset.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME()
{
    inline static constexpr u32 kMaxX = 10'000;
    inline static constexpr u32 kCapacity = kMaxX + 1;
    using Pbs = PyramidBitset<kCapacity>;
    inline static Pbs::WordType pbs_buffer[Pbs::kTotalWords];
    inline static u32 count[kCapacity];

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 minStoneSum(std::vector<int>& piles, u32 k) noexcept
    {
        Pbs pbs{pbs_buffer};

        for (int v : piles)
        {
            u16 x = v & 0xFFFF;
            [[assume(x < kCapacity)]];
            pbs_set<true>(pbs, x);
            ++count[x];
        }

        for (u16 value = pbs_max(pbs); k && value > 1; value = pbs_max(pbs))
        {
            u32 take = count[value] < k ? count[value] : k;
            k -= take;
            count[value] -= take;
            if (!count[value]) pbs_set<false>(pbs, value);

            value -= value / 2;
            pbs_set<true>(pbs, value);
            count[value] += take;
        }

        // Accumulate result and reset the state at the same time
        u32 ans = 0;
        while (!pbs_is_empty(pbs))
        {
            u16 v = pbs_max(pbs);
            pbs_set<false>(pbs, v);
            ans += u32{v} * count[v];
            count[v] = 0;
        }

        return ans;
    }
};
