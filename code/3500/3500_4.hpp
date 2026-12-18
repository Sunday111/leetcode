#include <vector>

#include "integral_aliases.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_4)
{
    static auto iif(bool c, auto a, auto b) { return b ^ ((a ^ b) * c); }

    inline static u32 psc[1001], pse[1001];
    inline static u64 dp[1001];
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u64 minimumCost(
        std::vector<int>& nums_,
        std::vector<int>& cost_,
        u64 k) noexcept
    {
        const u32 n = nums_.size() & ~u32{};
        const u32* nums = reinterpret_cast<const u32*>(&*nums_.begin());
        const u32* cost = reinterpret_cast<const u32*>(&*cost_.begin());

        for (u32 i = 0; i != n; ++i)
        {
            pse[i + 1] = pse[i] + nums[i];
            psc[i + 1] = psc[i] + cost[i];
        }

        u32 begin = 0, end = 1;
        u64 base = 0;
        for (u32 next = 1; end <= n; ++next)
        {
            bool done = next == end;
            u64 x = base + (pse[end] + k) * (psc[next] - psc[begin]);
            bool take = !done & (dp[next] <= x);
            base = iif(take, dp[next], base);
            begin = iif(take, next, begin);
            dp[end] = x + k * (psc[n] - psc[next]);
            next = iif(done, begin, next);
            end += done;
        }
        return dp[n];
    }
};
