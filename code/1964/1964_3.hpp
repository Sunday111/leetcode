#include <utility>
#include <vector>

#include "integral_aliases.hpp"
#include "pyramid_bitset/pbs_add.hpp"
#include "pyramid_bitset/pbs_next_inclusive.hpp"
#include "pyramid_bitset/pbs_remove.hpp"
#include "pyramid_bitset/pyramid_bitset.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_3)
{
    using Pbs = PyramidBitset<10'000'001>;
    inline static Pbs::WordType buffer[Pbs::kTotalWords];
    inline static u32 first[Pbs::kCapacity];
    inline static u32 tails[100'001];

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static auto longestObstacleCourseAtEachPosition(
        std::vector<int>& obstacles) noexcept
    {
        Pbs heights{buffer};
        u32 len = 0;
        for (u32& x : reinterpret_cast<std::vector<u32>&>(obstacles))
        {
            u32 pos = 0;
            if (x >= tails[len])
            {
                pos = ++len;
            }
            else
            {
                // Equal tails form a run. Replace only its first entry.
                u32 next = pbs_next_inclusive(heights, x + 1);
                pos = first[next]++;  // NOLINT
                if (pos == len || tails[pos + 1] != next)
                {
                    pbs_remove(heights, next);
                }
            }

            if (pbs_add(heights, x)) first[x] = pos;
            tails[pos] = x;
            x = pos;
        }

        for (u32 i = 1; i <= len; ++i)
        {
            if (tails[i] != tails[i - 1]) pbs_remove(heights, tails[i]);
        }
        return std::move(obstacles);
    }
};
