#include <algorithm>
#include <array>
#include <utility>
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

struct LC_SOLUTION_NAME(_5)
{
    inline static constexpr u32 kMaxN = 22;
    inline static constexpr u32 kStates = 1u << kMaxN;
    inline static u32 dp[kStates];
    inline static u64 words[pbs_required_buffer_words<kStates>()];

    template <u32 n>
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 impl(const u32* req, const u32* score) noexcept
    {
        auto reachable = pbs_make<1u << n>(words);
        using Mask = typename decltype(reachable)::ValueType;
        pbs_add(reachable, 0);
        dp[0] = 1;
        const u32 all_bits = (1u << n) - 1;

        while (!pbs_is_empty(reachable))
        {
            auto visited = pbs_min(reachable);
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
                if (!dp[next]) pbs_add(reachable, static_cast<Mask>(next));
                dp[next] = std::max(dp[next], curr + score[i] * pos);
            }
        }

        u32 result = dp[all_bits] - 1;
        dp[all_bits] = 0;
        return result;
    }

    inline static constexpr auto kImpl =
        []<u32... i>(std::integer_sequence<u32, i...>)
    {
        return std::array{impl<i + 2>...};
    }(std::make_integer_sequence<u32, kMaxN - 1>());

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

        return kImpl[n - 2](req, score);
    }
};
