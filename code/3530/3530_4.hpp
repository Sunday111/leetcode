#include <algorithm>
#include <vector>

#include "bitsets/bit_indices.hpp"
#include "bitsets/popcnt.hpp"
#include "integral_aliases.hpp"
#include "pyramid_bitset/pbs_add.hpp"
#include "pyramid_bitset/pbs_is_empty.hpp"
#include "pyramid_bitset/pbs_make.hpp"
#include "pyramid_bitset/pbs_min.hpp"
#include "pyramid_bitset/pbs_remove.hpp"
#include "pyramid_bitset/pbs_required_buffer_words.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_4)
{
    inline static constexpr u32 kMaxN = 22;
    inline static constexpr u32 kStates = 1u << kMaxN;
    inline static u32 dp[kStates];
    inline static u64 words[pbs_required_buffer_words<kStates>()];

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

        auto reachable = pbs_make<kStates>(words);
        pbs_add(reachable, 0);
        dp[0] = 1;
        const u32 all_bits = (1u << n) - 1;

        while (!pbs_is_empty(reachable))
        {
            u32 visited = pbs_min(reachable);
            pbs_remove(reachable, visited);
            u32 curr = dp[visited];
            if (visited == all_bits) break;
            dp[visited] = 0;
            u32 unvisited = all_bits ^ visited;
            u32 pos = 1 + popcnt(visited);
            for (u32 i : BitIndices{unvisited})
            {
                if (req[i] & unvisited) continue;
                u32 next = visited | (1u << i);
                if (!dp[next]) pbs_add(reachable, next);
                dp[next] = std::max(dp[next], curr + score[i] * pos);
            }
        }

        u32 result = dp[all_bits] - 1;
        dp[all_bits] = 0;
        return result;
    }
};
