#include <array>
#include <cstdint>
#include <vector>

#include "solution_name.hpp"
#include "runtime/sync_stdio.hpp"

struct LC_SOLUTION_NAME(_3)
{
    using u32 = std::uint32_t;
    [[gnu::flatten, gnu::no_sanitize_address]]
    static u32 longestArithmetic(const std::vector<int>& nums) noexcept
    {
        auto a = reinterpret_cast<const u32*>(nums.data());
        u32 n = nums.size() & ~u32{};
        std::array<u32, 4> l{0, 0, 1, 2}, d{0, 0, 0, a[1] - a[0]};
        u32 best = 3, prefix = 0;
        auto update = [&](u32 candidate)
        {
            best = candidate > best ? candidate : best;
        };
        for (u32 i = 2; i != n; ++i)
        {
            d = {d[1], d[2], d[3], a[i] - a[i - 1]};
            l = {l[1], l[2], l[3], l[3] + 1};
            if (d[3] != d[2])
            {
                l[3] = 2;
                update(l[2] + (prefix ? prefix : 1));
                bool extends_left = d[3] + d[2] == 2 * d[1];
                update(extends_left ? l[1] + 2 : 0);

                bool bridge = (i >= 3) & (d[2] + d[1] == 2 * d[3]);
                u32 left = d[0] == d[3] ? l[0] : 1;
                prefix = bridge ? 1 + left : 1;
            }
        }
        update(l[3] + prefix);
        return best;
    }
};
