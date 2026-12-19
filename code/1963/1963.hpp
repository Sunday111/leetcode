#include <algorithm>
#include <string_view>

#include "integral_aliases.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME()
{
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static auto minSwaps(std::string_view s) noexcept
    {
        u32 n = s.size() & ~u32{}, b = n, lo = n;
        for (char ch : s)
        {
            b += ch == '[' ? 1u : -1u;
            lo = std::min(lo, b);
        }
        return (n - lo + 1) >> 1;
    }
};
