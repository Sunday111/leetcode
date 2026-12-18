#pragma once

#include <immintrin.h>

#include <cstdint>
#include <cstring>
#include <string>
#include <utility>

#include "solution_name.hpp"
#include "runtime/sync_stdio.hpp"

class LC_SOLUTION_NAME(_avx2)
{
public:
    [[gnu::target("avx2"), gnu::no_sanitize_address]]
    static std::string resultingString(std::string& s) noexcept
    {
        using u32 = uint32_t;
        using Block [[gnu::vector_size(32)]] = signed char;
        constexpr u32 width = sizeof(Block);
        char* x = s.data();
        u32 n = static_cast<u32>(s.size()), i = 1;
        auto adj = [] [[gnu::always_inline]] (char a, char b)
        {
            return (0x8000'0080'0200'0002ULL >> ((a - b) & 63)) & 1;
        };
        while (i + width <= n)
        {
            Block previous, current;
            std::memcpy(&previous, x + i - 1, width);
            std::memcpy(&current, x + i, width);
            Block d = _mm256_abs_epi8(previous - current);
            if (_mm256_movemask_epi8((d == 1) | (d == 25))) break;
            i += width;
        }
        while (i < n && !adj(x[i - 1], x[i])) ++i;
        if (u32 l = i - 1; i < n)
        {
#pragma clang loop unroll_count(32)
            while (++i != n)
            {
                char c = x[i];
                if (l && adj(c, x[l - 1]))
                {
                    --l;
                }
                else
                {
                    x[l++] = c;
                }
            }
            s.erase(l);
        }
        return std::move(s);
    }
};
