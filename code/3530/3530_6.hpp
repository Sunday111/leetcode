#include <algorithm>
#include <utility>
#include <vector>

#include "bitsets/bit_indices.hpp"
#include "bitsets/popcnt.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_6)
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

        if (edges.empty())
        {
            u32 sorted[kMaxN];
            std::copy_n(score, n, sorted);
            std::sort(sorted, sorted + n);
            u32 profit = 0;
            for (u32 i = 0; i != n; ++i) profit += sorted[i] * (i + 1);
            return profit;
        }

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

        dp[0] = 1;
        const u32 all_bits = (1u << n) - 1;

        for (u32 visited = 0; visited != all_bits; ++visited)
        {
            u32 curr = dp[visited];
            if (!curr) continue;
            // All predecessors have smaller masks, so this entry is final.
            dp[visited] = 0;

            u32 unvisited = all_bits ^ visited;
            u32 pos = 1 + popcnt(visited);
            for (u32 i : BitIndices{unvisited})
            {
                if (req[i] & unvisited) continue;
                auto& next = dp[visited | (1u << i)];
                next = std::max(next, curr + score[i] * pos);
            }
        }

        return std::exchange(dp[all_bits], 0) - 1;
    }
};
