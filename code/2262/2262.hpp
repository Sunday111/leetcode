#include <algorithm>
#include <string_view>
#include <utility>

#include "integral_aliases.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME()
{
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static constexpr auto appealSum(std::string_view s) noexcept
    {
        u32 last[26], n = s.size() & ~u32{};
        std::ranges::fill(last, -1u);

        u64 a = 0;
        for (u32 i = 0; i != n; ++i)
        {
            a += u64{i - std::exchange(last[s[i] - 'a'], i)} * (n - i);
        }

        return a;
    }
};
