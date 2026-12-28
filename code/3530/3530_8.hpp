#include <algorithm>
#include <vector>

#include "bitsets/bit_indices.hpp"
#include "bitsets/ctr_zero.hpp"
#include "bitsets/popcnt.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_8)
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

        const u32 all = (1u << n) - 1;
        u32 weight[kMaxN], deps[kMaxN]{};
        // Remap scores and ancestor masks so each prerequisite occupies
        // a lower bit than the nodes that depend on it.
        {
            u32 req[24]{}, connected = 0;

            for (auto& e : edges)
            {
                auto p = &*e.begin();
                u32 from = p[0] & 31, to = p[1] & 31;
                [[assume(from != to)]];
                [[assume(from < kMaxN)]];
                [[assume(to < kMaxN)]];
                connected |= (1u << from) | (1u << to);
                req[to] |= (1u << from);
            }

            for (u32 k = 0; k != n; ++k)
            {
                u32 ancestors = req[k];
                for (auto& r : req)
                {
                    r |= (r & (1u << k)) ? ancestors : 0;
                }
            }

            // Every prerequisite has fewer ancestors than its dependants.
            u32 groups[kMaxN]{};
            for (u32 i : BitIndices{connected})
            {
                groups[popcnt(req[i])] |= 1u << i;
            }

            u32 bit[kMaxN];
            u32 rank = 0;
            for (u32 count = 0; count != n; ++count)
            {
                for (u32 i : BitIndices{groups[count]})
                {
                    bit[i] = 1u << rank;
                    weight[rank] = score[i];
                    for (u32 j : BitIndices{req[i]})
                    {
                        deps[rank] |= bit[j];
                    }
                    ++rank;
                }
            }

            // Isolated nodes can swap positions freely. Chain them by score
            // so only prefixes of the sorted sequence are considered.
            u32 first = rank;
            for (u32 i : BitIndices{all ^ connected})
            {
                weight[rank] = score[i];
                deps[rank] = (1u << rank) - (1u << first);
                ++rank;
            }
            if (n - first > 1)
            {
                std::sort(weight + first, weight + n);
            }
        }

        // Each mask is determined by its possible last nodes and their
        // ancestors. required[32] is empty when there is no higher last node.
        u32 required[33]{};
        for (u32 visited = 0, last = 0; visited != all;)
        {
            {
                // Carry and restore the forced bits.
                u32 i = ctr_zero(~visited);
                u32 higher = last & (visited + 1);
                required[i] = deps[i] | required[ctr_zero(higher)];
                last = higher | (1u << i);
                visited = last | required[i];
            }

            u32& best = dp[visited] = 0;
            for (u32 pos = popcnt(visited); u32 j : BitIndices{last})
            {
                u32 previous = visited ^ (1u << j);
                best = std::max(best, dp[previous] + weight[j] * pos);
            }
        }
        return dp[all];
    }
};
