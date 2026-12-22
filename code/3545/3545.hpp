#include <algorithm>
#include <numeric>
#include <string_view>

#include "solution_name.hpp"

struct LC_SOLUTION_NAME()
{
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static constexpr int minDeletion(std::string_view s, int k) noexcept
    {
        int f[26]{};
        for (char c : s) ++f[c - 'a'];
        std::ranges::sort(f, std::greater{});
        return std::accumulate(f + k, f + 26, 0);
    }
};
