#include <utility>
#include <vector>

#include "integral_aliases.hpp"
#include "pyramid_bitset/pbs_initialize.hpp"
#include "pyramid_bitset/pbs_next_inclusive.hpp"
#include "pyramid_bitset/pbs_set.hpp"
#include "pyramid_bitset/pyramid_bitset.hpp"
#include "radix_sort/radix_sort_indices_by.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_2)
{
    using Pbs = PyramidBitset<100'000>;
    inline static Pbs::WordType buffer[Pbs::kTotalWords];
    inline static u32 order[Pbs::kCapacity];

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static auto longestObstacleCourseAtEachPosition(
        std::vector<int>& obstacles) noexcept
    {
        auto* a = reinterpret_cast<u32*>(&*obstacles.begin());
        u32 n = obstacles.size() & ~u32{};
        for (u32 i = 0; i != n; ++i) order[i] = i;

        // Stable sorting lets equal heights extend a course in input order.
        radix_sort_indices_by<24, 12>(
            order,
            n,
            [a] [[gnu::always_inline]] (u32 i) { return a[i]; });

        Pbs tails{buffer};
        pbs_initialize<false>(tails, n);
        u32 len = 0;
        for (u32 i = 0; i != n; ++i)
        {
            u32 pos = order[i];
            // Each set bit is the earliest end position for its course length.
            u32 next = pbs_next_inclusive(tails, pos);
            if (next == Pbs::kCapacity)
            {
                a[pos] = ++len;
            }
            else
            {
                a[pos] = a[next];
                pbs_set<false>(tails, next);
            }
            pbs_set<true>(tails, pos);
        }

        return std::move(obstacles);
    }
};
