#include <vector>

#include "integral_aliases.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_5)
{
    static auto iif(bool c, auto a, auto b) { return b ^ ((a ^ b) * c); }

    inline static u32 psc[1001];
    inline static u64 dp[1001];
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u64 minimumCost(
        std::vector<int>& nums_,
        std::vector<int>& cost_,
        u64 k) noexcept
    {
        u32 n = nums_.size() & ~u32{};
        u32* nums = reinterpret_cast<u32*>(&*nums_.begin());
        u32* cost = reinterpret_cast<u32*>(&*cost_.begin());

        for (u32 i = 0; i != n; ++i)
        {
            psc[i + 1] = psc[i] + cost[i];
        }

        u32 prev = 0, begin = 0, end = 1;
        u64 base = 0;
        for (u32 next = 1; end <= n; ++next)
        {
            bool done = next == end;
            u32 se = prev + nums[end - 1];
            u64 x = base + (se + k) * (psc[next] - psc[begin]);
            bool take = !done & (dp[next] <= x);
            base = iif(take, dp[next], base);
            begin = iif(take, next, begin);
            dp[end] = x + k * (psc[n] - psc[next]);
            prev = iif(done, se, prev);
            next = iif(done, begin, next);
            end += done;
        }
        return dp[n];
    }
};
