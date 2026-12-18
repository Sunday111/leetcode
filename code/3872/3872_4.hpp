#include <algorithm>
#include <cstdint>
#include <vector>

#include "solution_name.hpp"
#include "runtime/sync_stdio.hpp"

struct LC_SOLUTION_NAME(_4)
{
    using u32 = std::uint32_t;
    static u32 max(u32 x, u32 y) noexcept { return x > y ? x : y; }
    [[gnu::flatten, gnu::no_sanitize_address]]
    static u32 longestArithmetic(std::vector<int>& nums) noexcept
    {
        auto a = reinterpret_cast<u32*>(&*nums.begin());
        u32 n = nums.size() & ~u32{};
        [[assume(n >= 4)]];
        u32 pp = a[1] - a[0], p = a[2] - a[1];
        u32 before = 1, clean = 1u + (p == pp);
        u32 fresh = 2, old = 0, best = clean + 1;
#pragma clang loop unroll_count(8)
        for (u32 i = 3; i != n; ++i)
        {
            u32 d = a[i] - a[i - 1];
            old = max(d == p ? old + 1 : 0u, 2 * d == pp + p ? fresh + 1 : 0u);
            fresh = 2 + (2 * pp == p + d ? before : 0u);
            before = clean;
            clean = d == p ? clean + 1 : 1u;
            best = max(max(best, clean + 1), max(fresh, old));
            pp = p;
            p = d;
        }
        return std::min(best, n - 1) + 1;
    }
};
