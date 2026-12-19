#include <immintrin.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cstring>
#include <string_view>

#include "integral_aliases.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_2)
{
    // Maximum excess of closing brackets in a prefix of each 8-bit mask.
    inline static constexpr auto peak = []
    {
        std::array<u8, 256> t{};
        for (u32 i = 1; i != 256; ++i)
        {
            u32 x = t[i >> 1];
            t[i] = ((i & 1) ? x + 1 : x - !!x) & 0xFF;
        }
        return t;
    }();

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static auto minSwaps(std::string_view s) noexcept
    {
        using Block [[gnu::vector_size(32)]] = u8;
        auto* p = reinterpret_cast<const u8*>(s.data());
        u32 n = s.size() & ~u32{}, b = n, best = n, i = 0;
#pragma clang loop unroll_count(4)
        for (; i + 64 <= n; i += 64)
        {
            Block x[2];
            std::memcpy(x, p + i, 64);
            u32 lo = std::bit_cast<u32>(_mm256_movemask_epi8(x[0] == ']'));
            u32 hi = std::bit_cast<u32>(_mm256_movemask_epi8(x[1] == ']'));
            u64 mask = lo | (u64{hi} << 32);
            u32 closes = static_cast<u32>(__builtin_popcountll(mask));
            u32 end = b + 2 * closes - 64;
            best = std::max(best, end);

            // The peak cannot exceed b + closes.
            if (b + closes > best)
            {
                for (u32 j = 0; j != 64; j += 8)
                {
                    u32 bits = (mask >> j) & 0xFF;
                    best = std::max(b + peak[bits], best);
                    b += 2 * static_cast<u32>(__builtin_popcount(bits)) - 8;
                }
            }
            b = end;
        }

        for (; i != n; ++i)
        {
            b += p[i] - 92u;  // '[' is 91 and ']' is 93.
            best = std::max(best, b);
        }
        return (best - n + 1) >> 1;
    }
};
