#include <algorithm>
#include <cstdint>
#include <cstring>
#include <vector>

#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_3)
{
    using u32 = std::uint32_t;

    inline static constexpr u32 kMaxX = 10'000;
    inline static u32 count[kMaxX + 1];

    [[gnu::target("avx2"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 minStoneSum(std::vector<int>& piles, u32 k) noexcept
    {
        std::memset(count, 0, sizeof count);
#pragma clang loop unroll_count(8)
        for (int v : piles) ++count[v & 0xFFFF];

        u32 h = kMaxX / 2, f = count[2 * h] + count[2 * h - 1];
#pragma clang loop unroll_count(4)
        while (h > 1 && f < k)
        {
            k -= f;
            count[h--] += f;
            f = count[2 * h] + count[2 * h - 1];
        }

        u32 a = 0;
        for (u32 v = 1; v <= 2 * h; ++v) a += v * count[v];

        return a - k * (h - 1) - std::min(k, count[2 * h]);
    }
};
