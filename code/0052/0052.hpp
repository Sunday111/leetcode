#pragma once

#include <array>
#include <bit>

#include "integral_aliases.hpp"

template <u8 n>
class SolutionT
{
public:
    u32 r = 0;
    std::array<u16, n> grid{};

    void add_queen(u8 x, u8 y) noexcept
    {
        grid[y] = 0xFFFF;
        const u16 m = (1 << x) & 0xFFFF;
        u16 left = m, right = m;
        for (u8 yy = y + 1; yy != n; ++yy)
        {
            grid[yy] |= (m | (left <<= 1) | (right >>= 1));
        }
    }

    template <u8 y = 0>
    constexpr void solve() noexcept
    {
        if constexpr (y == n)
        {
            ++r;
        }
        else
        {
            constexpr u16 full = (0xFFFF >> (16 - n)) & 0xFFFF;
            u16 row = grid[y] & full;
            while (row != full)
            {
                u8 x = std::countr_one(row) & 0xFF;
                row |= 1u << x;
                auto saved = grid;
                add_queen(x, y);
                solve<y + 1>();
                grid = saved;
            }
        }
    }
};

class Solution
{
public:
    template <u8 n>
    [[nodiscard, gnu::always_inline]] inline static u32 solve() noexcept
    {
        SolutionT<n> s{};
        s.solve();
        return s.r;
    }

    [[nodiscard]] static constexpr u32 totalNQueens(u8 n) noexcept
    {
        constexpr std::array fn{
            &Solution::solve<1>,
            &Solution::solve<2>,
            &Solution::solve<3>,
            &Solution::solve<4>,
            &Solution::solve<5>,
            &Solution::solve<6>,
            &Solution::solve<7>,
            &Solution::solve<8>,
            &Solution::solve<9>,
        };

        return fn[n - 1]();
    }
};

#include "runtime/sync_stdio.hpp"
