#include <vector>

#include "exch.hpp"
#include "integral_aliases.hpp"
#include "minmax/min2.hpp"
#include "solution_name.hpp"
#include "runtime/sync_stdio.hpp"

class LC_SOLUTION_NAME(_2)
{
public:
    inline static u16 buf[1000];

    [[gnu::flatten, gnu::target("arch=skylake"), gnu::no_sanitize_address]]
    static u32 countPyramids(const std::vector<std::vector<int>>& gg) noexcept
    {
        const u32 w = gg[0].size() & ~u32{}, h = gg.size() & ~u32{};
        if (w == 1 || h == 1) return 0;
        const auto g = reinterpret_cast<const std::vector<u32>*>(gg.data());

        [[assume(w <= 1000)]];
        [[assume(h <= 1000)]];

        auto fn = [&](u32 y, u32 y1, bool d)
        {
            auto row = g[y].data();
            for (u32 x = 0; x != w; ++x) buf[x] = row[x] & 0xFFFF;
            u32 a = 0;
            while ((y += 1u - 2 * u32{d}) != y1)
            {
                row = g[y].data();
                u32 p = buf[0], l = buf[0] = row[0] & 1;
                for (u32 x = 1; x != w; ++x)
                {
                    u32 b = row[x] & 1;
                    l = (l + b) & -b;
                    u32 h = min2(p + 1, (l + 1) / 2);
                    p = exch(buf[x], h & 0xFFFF);
                    a += h - b;
                }
            }
            return a;
        };

        return fn(0, h, 0) + fn(h - 1, -1u, 1);
    }
};
