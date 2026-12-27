#include <algorithm>
#include <vector>

#include "integral_aliases.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_3)
{
    inline static u32 p[100'001];

    [[gnu::flatten, gnu::no_sanitize_address]]
    static u32 minLights(std::vector<int>& lights) noexcept
    {
        auto* l = reinterpret_cast<const u32*>(&*lights.begin());
        u32 n = static_cast<u32>(lights.size());
        for (u32 i = 0; i != n; ++i)
        {
            u32 v = l[i];
            u32 begin = std::max(i, v) - v;
            // For a zero radius both updates cancel at i.
            u32 end = std::min(i + v + !!v, n);
            ++p[begin];
            --p[end];
        }

        u32 ans = 0;
        u32 num_lamps = 0;
        u32 remaining = 0;
        for (u32 i = 0; i != n; ++i)
        {
            num_lamps += p[i];
            p[i] = 0;
            u32 add = !(num_lamps | remaining);
            ans += add;
            // A new light covers two more positions, then one, then none.
            remaining = add ? 2 : remaining >> 1;
        }
        p[n] = 0;

        return ans;
    }
};
