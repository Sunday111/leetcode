#include <bit>
#include <vector>

#include "integral_aliases.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_2)
{
    [[nodiscard]] static constexpr auto toggleLightBulbs(
        const std::vector<int>& bulbs) noexcept
    {
        u64 words[2]{};
        for (int i : bulbs) words[i >> 6] ^= u64{1} << (i & 63);

        std::vector<int> r;
        int n = std::popcount(words[0]) + std::popcount(words[1]);
        r.reserve(static_cast<u32>(n));
        auto append = [&r](u64 word, int base)
        {
            for (; word; word &= word - 1)
            {
                r.emplace_back(base + std::countr_zero(word));
            }
        };
        append(words[0], 0);
        append(words[1], 64);
        return r;
    }
};
