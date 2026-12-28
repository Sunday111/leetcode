#include <algorithm>
#include <vector>

#include "bitsets/bit_indices.hpp"
#include "bitsets/next_with_same_popcount.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_2)
{
    inline static constexpr u32 kMaxN = 22;
    inline static u32 dp[1u << kMaxN];

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 maxProfit(
        u32 n,
        std::vector<std::vector<int>>& edges,
        std::vector<int>& scores) noexcept
    {
        [[assume(n <= kMaxN)]];
        [[assume(n != 0)]];
        const u32* score = reinterpret_cast<const u32*>(&*scores.begin());

        u32 req[32]{};

        for (auto& e : edges)
        {
            auto p = &*e.begin();
            u32 from = p[0] & 31, to = p[1] & 31;
            [[assume(from != to)]];
            [[assume(from < kMaxN)]];
            [[assume(to < kMaxN)]];
            req[to] |= (1u << from);
        }

        const u32 m = 1 << n;
        std::fill_n(dp, m, 0);
        dp[0] = 1;
        const u32 all_bits = m - 1;

        for (u32 num_visited = 0; num_visited != n; ++num_visited)
        {
            for (u32 unvisited = all_bits >> num_visited; unvisited <= all_bits;
                 unvisited = next_with_same_popcount(unvisited))
            {
                u32 visited = all_bits & ~unvisited;
                if (!dp[visited]) continue;
                for (u32 i : BitIndices{unvisited})
                {
                    if (req[i] & unvisited) continue;
                    u32 s = score[i] * (1 + num_visited);
                    u32 next = visited | (1u << i);
                    dp[next] = std::max(dp[next], dp[visited] + s);
                }
            }
        }

        return dp[all_bits] - 1;
    }
};
