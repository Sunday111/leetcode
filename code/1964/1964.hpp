#include <algorithm>
#include <vector>

#include "integral_aliases.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME()
{
    inline static u32 tails[100'000];
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static auto longestObstacleCourseAtEachPosition(
        std::vector<int>& obstacles) noexcept
    {
        u32 len = 0;

        for (u32& x : reinterpret_cast<std::vector<u32>&>(obstacles))
        {
            auto it = std::ranges::upper_bound(tails, tails + len, x);
            u32 pos = static_cast<u32>(it - tails);

            tails[pos] = x;
            len += (pos == len);
            x = pos + 1;
        }

        return std::move(obstacles);
    }
};
