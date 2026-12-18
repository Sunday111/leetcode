#include <vector>

#include "integral_aliases.hpp"
#include "lower_bound.hpp"
#include "minmax/upd_max.hpp"
#include "minmax/upd_min.hpp"
#include "radix_sort/adaptive_sort.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME()
{
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    u32 maxDistance(std::vector<int>& p_, u32 m) noexcept
    {
        auto* p = reinterpret_cast<u32*>(&*p_.begin());
        u32 n = p_.size() & ~u32{};
        if (m == 2)
        {
            u32 hi = p[0], lo = hi;
            for (u32 i = 1; i != n; ++i)
            {
                upd_min(lo, p[i]);
                upd_max(hi, p[i]);
            }
            return hi - lo;
        }
        adaptive_sort<30>(p, n);
        return lower_bound(
                   1u,
                   (p[n - 1] - p[0]) / (m - 1) + 1,
                   [&](u32 x)
                   {
                       u32 t = m - 1;
                       for (u32 i = 1, prev = p[0]; t && i != n; ++i)
                       {
                           if (p[i] - prev >= x)
                           {
                               --t;
                               prev = p[i];
                           }
                       }
                       return t;
                   }) -
               1;
    }
};
