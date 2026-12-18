#include <vector>

#include "integral_aliases.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_6)
{
    static auto iif(bool c, auto a, auto b) { return b ^ ((a ^ b) * c); }

    template <typename T>
    static auto cast(auto& x)
    {
        return reinterpret_cast<T*>(&*std::begin(x));
    }

    inline static u64 dp[1001];
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u64 minimumCost(
        std::vector<int>& nums_,
        std::vector<int>& cost_,
        u64 k) noexcept
    {
        u32 n = nums_.size() & ~u32{};
        auto nums = cast<u32>(nums_), cost = cast<u32>(cost_);

        u32 sc = 0;
        for (u32 i = 0; i != n; ++i) sc += cost[i];

        u32 cb = sc, cn = sc;
        u32 prev = 0, begin = 0, end = 1;
        u64 base = 0;
        for (u32 next = 1; end <= n; ++next)
        {
            cn -= cost[next - 1];
            bool done = next == end;
            u32 se = prev + nums[end - 1];
            u64 x = base + (se + k) * (cb - cn);
            bool take = !done & (dp[next] <= x);
            base = iif(take, dp[next], base);
            begin = iif(take, next, begin);
            dp[end] = x + k * cn;
            prev = iif(done, se, prev);
            cb = iif(take, cn, cb);
            cn = iif(done, cb, cn);
            next = iif(done, begin, next);
            end += done;
        }
        return dp[n];
    }
};
