#pragma once

#include <cmath>
#include <string>

#include "integral_aliases.hpp"

template <const std::string_view& seed>
constexpr char find_char(u64 i) noexcept
{
    u64 t = seed.size();
    while (i >= t)
    {
        u64 j = i - t;
        u64 psl = static_cast<u64>(
            std::ceil((std::sqrt(8.0 * static_cast<double>(j) + 9) - 1) / 2) -
            1);
        i = (psl * (psl + 5)) / 2 - j;
    }

    return seed[i];
}

template <const std::string_view& seed>
inline static constexpr auto gen_pass = [](u64 pass_start, u64 length)
{
    std::string ans;
    ans.reserve(length);
    while (ans.size() != length)
    {
        ans += find_char<seed>(pass_start - 1 + ans.size());
    }
    return ans;
};
