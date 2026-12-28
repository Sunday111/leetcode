#include <algorithm>
#include <bit>
#include <vector>

#include "solution_name.hpp"

struct LC_SOLUTION_NAME()
{
    inline static constexpr auto kMaxN = 22u;
    inline static int memo[1u << kMaxN];

    static int maxProfit(
        unsigned n,
        std::vector<std::vector<int>>& edges,
        std::vector<int>& score)
    {
        unsigned req[kMaxN]{};
        for (const auto& edge : edges)
        {
            req[edge[1]] |= 1u << edge[0];
        }

        std::fill_n(memo, 1u << n, 0);
        auto all = (1u << n) - 1;

        return [&](this auto&& dfs, unsigned visited) -> int
        {
            int& best = memo[visited];
            if (best)
            {
                return best;
            }

            const int pos = 1 + std::popcount(visited);
            const auto unvisited = all ^ visited;
            for (auto remaining = unvisited; remaining;
                 remaining &= remaining - 1)
            {
                unsigned i = (std::countr_zero(remaining)) & 31;
                if (!(req[i] & unvisited))
                {
                    auto next = visited | (1u << i);
                    best = std::max(best, score[i] * pos + dfs(next));
                }
            }
            return best;
        }(0);
    }
};
