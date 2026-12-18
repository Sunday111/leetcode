#include <vector>

#include "integral_aliases.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_2)
{
    inline static u32 psc[1001];
    inline static u64 dp[1001];
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u64 minimumCost(
        std::vector<int>& nums_,
        std::vector<int>& cost_,
        u64 k) noexcept
    {
        const u32 n = nums_.size() & ~u32{};
        const u32* nums = reinterpret_cast<const u32*>(nums_.data());
        const u32* cost = reinterpret_cast<const u32*>(cost_.data());

        for (u32 i = 0; i != n; ++i)
        {
            psc[i + 1] = psc[i] + cost[i];
        }

        u32 se = 0, begin = 0;
        for (u32 end = 1; end <= n; ++end)
        {
            se += nums[end - 1];
            for (u32 next = begin + 1; next != end; ++next)
            {
                if (dp[next] <= dp[begin] + (se + k) * (psc[next] - psc[begin]))
                {
                    begin = next;
                }
            }

            dp[end] = dp[begin] + u64{se} * (psc[end] - psc[begin]) +
                      k * (psc[n] - psc[begin]);
        }
        return dp[n];
    }
};
