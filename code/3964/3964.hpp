#include <utility>
#include <vector>

#include "integral_aliases.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME()
{
    inline static u32 p[100'001];

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 impl(u32* l, const u32 n) noexcept
    {
        for (u32 i = 0; i != n; ++i)
        {
            u32 v = l[i];
            if (v)
            {
                u32 begin = std::max(i, v) - v;
                u32 end = std::min(i + v + 1, n);
                ++p[begin];
                --p[end];
            }
        }

        u32 ans = 0;
        u32 num_lamps = 0;
        u32 gap = 0;
        for (u32 i = 0; i != n; ++i)
        {
            num_lamps += std::exchange(p[i], 0);
            if (num_lamps == 0)
            {
                ++gap;
                if (gap == 3)
                {
                    gap = 0;
                    ++ans;
                }
            }
            else
            {
                ans += gap != 0;
                gap = 0;
            }
        }
        p[n] = 0;

        return ans + !!gap;
    }

    static auto minLights(std::vector<int>& lights)
    {
        return impl(
            reinterpret_cast<u32*>(&*lights.begin()),
            static_cast<u32>(lights.size()));
    }
};
