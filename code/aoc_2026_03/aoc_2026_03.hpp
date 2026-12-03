#pragma once

#include <algorithm>
#include <cctype>
#include <string_view>
#include <vector>

#include "bitsets/bitset_view/bsv_get.hpp"
#include "bitsets/bitset_view/bsv_required_buffer_words.hpp"
#include "bitsets/bitset_view/bsv_set.hpp"
#include "integral_aliases.hpp"

template <BitsetWord Word>
struct BitGrid
{
    u32 width, height;
    std::vector<u64> words;

    BitGrid(u32 w, u32 h)
        : width{w},
          height{h},
          words(bsv_required_buffer_words<u64>(u64{w} * h))
    {
    }

    bool operator[](u32 x, u32 y) const
    {
        const BitsetView<const u64> bits{words.data(), u64{width} * height};
        return bsv_get(bits, u64{y} * width + x);
    }
};

inline static constexpr auto to_grid =
    [](std::string_view input) -> BitGrid<u64>
{
    using IsSpace = int(int);
    constexpr IsSpace* is_space = std::isspace;

    while (!input.empty() && is_space(input.front()))
    {
        input.remove_prefix(1);
    }
    if (input.empty()) return {0, 0};

    const auto first_row_end = std::ranges::find_if(input, is_space);
    const auto width = static_cast<u32>(first_row_end - input.begin());
    const auto spaces = std::ranges::count_if(input, is_space);
    const u64 cells = input.size() - static_cast<u64>(spaces);
    BitGrid<u64> grid{width, static_cast<u32>(cells / width)};
    const BitsetView bits{grid.words.data(), cells};
    u64 index = 0;
    for (char c : input)
    {
        bsv_set_if<true>(bits, index, c == '#');
        index += !is_space(c);
    }
    return grid;
};

template <bool rotate>
inline static constexpr auto solve = [](std::string_view input)
{
    const BitGrid g = to_grid(input);
    const u32 h = g.height, w = g.width;

    u32 ans = 0;
    for (u32 p1y = 0; p1y != h; ++p1y)
    {
        for (u32 p1x = 0; p1x != w; ++p1x)
        {
            if (!g[p1x, p1y]) continue;

            const u32 lim_t1 = std::min(w - p1x, h - p1y);
            for (u32 t1 = 1; t1 != lim_t1; ++t1)
            {
                u32 p2x = p1x + t1;
                u32 p4y = p1y + t1;
                u32 lim_t2 = std::min((p1x & -u32{rotate}) + 1, h - p1y - t1);
                for (u32 t2 = 0; t2 != lim_t2; ++t2)
                {
                    bool p2 = g[p2x, p1y + t2];
                    bool p3 = g[p2x - t2, p4y + t2];
                    bool p4 = g[p1x - t2, p4y];
                    ans += p2 & p3 & p4;
                }
            }
        }
    }

    return ans;
};

inline static constexpr auto part1 = solve<false>;
inline static constexpr auto part2 = solve<true>;
