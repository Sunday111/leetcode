#include <algorithm>
#include <cstdint>
#include <cstring>
#include <vector>

#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_2)
{
    using u32 = std::uint32_t;

    inline static constexpr u32 kMaxX = 10'000;
    inline static u32 count[kMaxX + 1];

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 minStoneSum(std::vector<int>& piles, u32 k) noexcept
    {
        std::memset(count, 0, sizeof count);
        u32 ans = 0;
        for (int v : piles)
        {
            u32 x = v & 0xFFFF;
            [[assume(x <= kMaxX)]];
            ++count[x];
            ans += x;
        }

        for (u32 v = kMaxX; k && v > 1; --v)
        {
            u32 take = std::min(k, count[v]);
            k -= take;
            ans -= take * (v / 2);
            count[v - v / 2] += take;
        }

        return ans;
    }
};
