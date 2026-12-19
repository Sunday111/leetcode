#include <cstring>
#include <utility>
#include <vector>

#include "bitsets/ctl_zero.hpp"
#include "int_if.hpp"
#include "integral_aliases.hpp"
#include "pyramid_bitset/pbs_add.hpp"
#include "pyramid_bitset/pbs_initialize.hpp"
#include "pyramid_bitset/pbs_next_inclusive.hpp"
#include "pyramid_bitset/pbs_remove.hpp"
#include "pyramid_bitset/pyramid_bitset.hpp"
#include "radix_sort/radix_sort_indices_by.hpp"
#include "radix_sort/radix_sort_storage.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_4)
{
    static constexpr u32 kMaxN = 100'000;
    static constexpr u32 kEnd = 25 * 4096;
    using Pbs = PyramidBitset<kEnd + 1>;
    inline static Pbs::WordType buffer[Pbs::kTotalWords];
    inline static u32 order[kMaxN];

    // Stable ordering keeps equal heights in input order.
    static void sort_positions(const u32* a, u32 n, u32 lo, u32 range) noexcept
    {
        if (n < 3'072)
        {
            for (u32 i = 0; i != n; ++i) order[i] = i;
            radix_sort_indices_by<24, 8>(
                order,
                n,
                [a] [[gnu::always_inline]] (u32 i) { return a[i]; });
            return;
        }

        u32 low[4096], high[4096];
        if (range < 4096)
        {
            std::memset(low, 0, (range + 1) * sizeof(u32));
            for (u32 i = 0; i != n; ++i) ++low[a[i] - lo];
            for (u32 i = 0, sum = 0; i <= range; ++i)
            {
                u32 freq = low[i];
                low[i] = sum;
                sum += freq;
            }
            for (u32 i = 0; i != n; ++i) order[low[a[i] - lo]++] = i;
            return;
        }

        // Split at most 24 bits evenly between the two radix passes.
        u32 shift = (33 - ctl_zero(range)) / 2;
        u32 bins = 1u << shift, mask = bins - 1;
        std::memset(low, 0, bins * sizeof(u32));
        std::memset(high, 0, bins * sizeof(u32));
        for (u32 i = 0; i != n; ++i)
        {
            u32 x = a[i] - lo;
            ++low[x & mask];
            ++high[x >> shift];
        }
        for (u32 i = 0, l = 0, h = 0; i != bins; ++i)
        {
            u32 x = low[i], y = high[i];
            low[i] = l;
            high[i] = h;
            l += x;
            h += y;
        }

        // Pack the high digit with the 17-bit index for a sequential read.
        auto* tmp = RadixSortStorage::scratch<u32, 100'001>;
        for (u32 i = 0; i != n; ++i)
        {
            u32 x = a[i] - lo;
            tmp[low[x & mask]++] = ((x >> shift) << 17) | i;
        }
        for (u32 i = 0; i != n; ++i)
        {
            u32 x = tmp[i];
            order[high[x >> 17]++] = x & 0x1FFFF;
        }
    }

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static auto longestObstacleCourseAtEachPosition(
        std::vector<int>& obstacles) noexcept
    {
        auto* a = reinterpret_cast<u32*>(&*obstacles.begin());
        u32 n = obstacles.size() & ~u32{};
        u32 lo = a[0], hi = a[0], up = 0, down = 0;
        for (u32 i = 1; i != n; ++i)
        {
            lo = a[i] < lo ? a[i] : lo;
            hi = a[i] > hi ? a[i] : hi;
            down |= a[i - 1] > a[i];
            up |= a[i - 1] <= a[i];
        }
        if (!down || !up)
        {
            for (u32 i = 0; i != n; ++i) a[i] = up * i + 1;
            return std::move(obstacles);
        }

        sort_positions(a, n, lo, hi - lo);

        Pbs tails{buffer};
        pbs_initialize<false>(tails);
        // n represents an append. Keep a later group occupied for lookups.
        pbs_add(tails, n);
        pbs_add(tails, kEnd);
        u32 len = 0;
        for (u32 i = 0; i != n; ++i)
        {
            u32 pos = order[i];
            [[assume(pos < kMaxN)]];
            u32 next = pbs_next_inclusive(tails, pos);
            [[assume(next <= kMaxN)]];
            bool append = next == n;
            len += append;
            a[pos] = iif(append, len, a[append ? 0 : next]);
            pbs_add(tails, pos);
            pbs_remove(tails, next, !append);
        }
        return std::move(obstacles);
    }
};
