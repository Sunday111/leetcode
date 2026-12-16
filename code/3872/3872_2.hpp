#include <array>
#include <vector>

#include "integral_aliases.hpp"
#include "minmax/max2.hpp"
#include "minmax/upd_max.hpp"
#include "solution_name.hpp"

class LC_SOLUTION_NAME(_2)
{
public:
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 longestArithmetic(const std::vector<int>& nums)
    {
        auto a = reinterpret_cast<const u32*>(nums.data());
        u32 n = nums.size() & ~u32{};
        std::array<u32, 3> l{0, 1, 2}, d{0, 0, a[1] - a[0]};
        u32 best = 3, prefix = 0;
        for (u32 i = 2; i != n; ++i)
        {
            u32 next_diff = a[i] - a[i - 1];
            u32 length = l[2] + 1;
            if (next_diff != d[2])
            {
                length = 2;
                upd_max(best, l[2] + max2(prefix, 1u));
                bool extends_left = next_diff + d[2] == 2 * d[1];
                upd_max(best, (l[1] + 2) & -u32{extends_left});

                bool bridge = (i >= 3) & (d[2] + d[1] == 2 * next_diff);
                u32 left = 1 + ((l[0] - 1) & -u32{d[0] == next_diff});
                prefix = 1 + (left & -u32{bridge});
            }
            d = {d[1], d[2], next_diff};
            l = {l[1], l[2], length};
        }
        return upd_max(best, l[2] + prefix);
    }
};
