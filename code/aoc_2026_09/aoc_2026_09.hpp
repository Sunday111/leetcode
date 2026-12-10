#pragma once

#include <algorithm>
#include <array>
#include <bitset>
#include <iterator>
#include <cassert>
#include <cstdio>
#include <print>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

#include "cast/cast.hpp"
#include "integral_aliases.hpp"
#include "union_find.hpp"

enum class Tile : char
{
    Obstruction = '#',
    Damaged = '.',
    Vertical = '|',
    Horizontal = '-',
    DownRight = 'F',
    DownLeft = '7',
    UpRight = 'L',
    UpLeft = 'J',
};

enum class Direction : u8
{
    Left,
    Right,
    Up,
    Down,
};

constexpr bool blocks(Tile tile, Direction side) noexcept
{
    using enum Direction;
    switch (tile)
    {
    case Tile::Obstruction:
        return true;
    case Tile::Damaged:
        return false;
    case Tile::Vertical:
        return side == Left || side == Right;
    case Tile::Horizontal:
        return side == Up || side == Down;
    case Tile::DownRight:
        return side == Up || side == Left;
    case Tile::DownLeft:
        return side == Up || side == Right;
    case Tile::UpRight:
        return side == Down || side == Left;
    case Tile::UpLeft:
        return side == Down || side == Right;
    }
    std::unreachable();
}

constexpr bool has_output(Tile tile, Direction side) noexcept
{
    return tile != Tile::Damaged && !blocks(tile, side);
}

struct Grid
{
    u32 width, height;
    std::vector<Tile> tiles;

    template <typename Self>
    decltype(auto) operator[](this Self&& self, u32 x, u32 y) noexcept
    {
        return std::forward<Self>(self).tiles[u64{y} * self.width + x];
    }

    bool can_put(u32 x, u32 y, Tile tile) const noexcept
    {
        using enum Direction;
        assert(x > 0 && x < width - 1 && y > 0 && y < height - 1);
        auto matches = [tile](Direction side, Tile neighbour, Direction facing)
        {
            return tile == Tile::Damaged || neighbour == Tile::Damaged ||
                   has_output(tile, side) == has_output(neighbour, facing);
        };
        return matches(Left, (*this)[x - 1, y], Right) &&
               matches(Right, (*this)[x + 1, y], Left) &&
               matches(Up, (*this)[x, y - 1], Down) &&
               matches(Down, (*this)[x, y + 1], Up);
    }

    u64 get_print_time() const noexcept
    {
        auto base_time = [](Tile tile) -> u32
        {
            using enum Tile;
            switch (tile)
            {
            case Obstruction:
            case Damaged:
                return 0;
            case Vertical:
                return 2;
            case Horizontal:
                return 3;
            case DownRight:
                return 5;
            case DownLeft:
                return 7;
            case UpRight:
                return 11;
            case UpLeft:
                return 13;
            }
            std::unreachable();
        };
        u64 total = 0;
        for (u32 y = 1; y < height - 1; ++y)
        {
            for (u32 x = 1; x < width - 1; ++x)
            {
                const u64 factor = y + u64{1000} * (x - 1);
                total += factor * base_time((*this)[x, y]);
            }
        }
        return total;
    }
};

inline Grid parse_grid(std::string_view input)
{
    const auto first = input.find_first_not_of("\r\n");
    if (first == input.npos)
    {
        return {2, 2, std::vector<Tile>(4, Tile::Obstruction)};
    }
    input = input.substr(first, input.find_last_not_of("\r\n") - first + 1);

    const u32 width =
        cast<u32>(input.substr(0, input.find_first_of("\r\n")).size()) + 2;
    const u32 height = cast<u32>(std::ranges::count(input, '\n')) + 3;
    Grid grid{
        width,
        height,
        std::vector<Tile>(u64{width} * height, Tile::Obstruction)};
    u32 row = 1;
    for (auto chars : input | std::views::split('\n'))
    {
        std::string_view line{chars};
        if (line.ends_with('\r')) line.remove_suffix(1);
        assert(line.size() == width - 2);
        assert(line.find_first_not_of("#.|-F7LJ") == line.npos);
        u32 col = 1;
        for (char glyph : line) grid[col++, row] = static_cast<Tile>(glyph);
        ++row;
    }
    return grid;
}

inline void print_grid(const Grid& grid)
{
    for (u32 row = 0; row != grid.height; ++row)
    {
        const auto* glyphs = reinterpret_cast<const char*>(&grid[0, row]);
        std::println("{}", std::string_view{glyphs, grid.width});
    }
}

inline constexpr Tile trace_shapes[]{
    Tile::Vertical,
    Tile::Horizontal,
    Tile::DownRight,
    Tile::DownLeft,
    Tile::UpRight,
    Tile::UpLeft};

inline Grid deduce_grid(std::string_view input)
{
    auto g = parse_grid(input);
    const u32 xb = 1, xe = g.width - 1;
    const u32 yb = 1, ye = g.height - 1;

    bool changed = true;
    while (std::exchange(changed, false))
    {
        print_grid(g);
        for (u32 y = yb; y != ye; ++y)
        {
            for (u32 x = xb; x != xe; ++x)
            {
                if (g[x, y] != Tile::Damaged) continue;

                Tile opts[6];
                u32 num_opts = 0;

                for (Tile candidate : trace_shapes)
                {
                    if (g.can_put(x, y, candidate))
                    {
                        opts[num_opts++] = candidate;
                    }
                }

                if (num_opts == 1)
                {
                    g[x, y] = opts[0];
                    changed = true;
                }
            }
        }
    }
    return g;
}

inline static constexpr auto part1 = [](std::string_view input) -> u64
{
    return deduce_grid(input).get_print_time();
};

inline static constexpr auto part2 = [](std::string_view input) -> u64
{
    auto g = deduce_grid(input);
    constexpr u32 shape_count = std::size(trace_shapes);
    using Candidates = std::bitset<shape_count>;
    constexpr Direction sides[]{
        Direction::Left,
        Direction::Right,
        Direction::Up,
        Direction::Down};
    const u32 step[]{u32{} - 1, 1, u32{} - g.width, g.width};
    const u32 n = cast<u32>(g.tiles.size());
    std::vector<Candidates> options(n);
    std::array<Candidates, 4> open{};
    for (u32 d = 0; d != 4; ++d)
    {
        for (u32 i = 0; i != shape_count; ++i)
        {
            open[d].set(i, has_output(trace_shapes[i], sides[d]));
        }
    }

    std::vector<u32> damaged;
    u32 trace_count = 0;
    for (u32 cell = 0; cell != n; ++cell)
    {
        const Tile tile = g.tiles[cell];
        if (tile == Tile::Obstruction)
        {
            continue;
        }
        ++trace_count;
        if (tile != Tile::Damaged) continue;
        damaged.push_back(cell);
        for (u32 i = 0; i != shape_count; ++i)
        {
            options[cell].set(
                i,
                g.can_put(cell % g.width, cell / g.width, trace_shapes[i]));
        }
    }

    std::vector<UnionFind<u32>::Node> nodes(n);
    UnionFind<u32> segments(nodes.data(), n);
    // A placed trace includes the endpoints it reaches on damaged cells.
    auto connect = [&](u32 cell, Tile tile)
    {
        for (u32 d = 0; d != 4; ++d)
        {
            if (has_output(tile, sides[d]))
            {
                segments.merge(cell, cell + step[d]);
            }
        }
    };
    for (u32 cell = 0; cell != n; ++cell)
    {
        connect(cell, g.tiles[cell]);
    }

    auto fits = [&](u32 cell, u32 shape)
    {
        const u32 segment = segments.find(cell);
        u32 attached = segment, length = nodes[segment].size;
        for (u32 d = 0; d != 4; ++d)
        {
            const u32 next = cell + step[d];
            const bool output = open[d][shape];
            if (g.tiles[next] != Tile::Damaged)
            {
                if (has_output(g.tiles[next], sides[d ^ 1]) != output)
                {
                    return false;
                }
                continue;
            }
            const auto facing = open[d ^ 1];
            if ((options[next] & (output ? facing : ~facing)).none())
            {
                return false;
            }
            if (!output)
            {
                continue;
            }

            // Joining either segment already touched by this shape closes a
            // loop.
            const u32 other = segments.find(next);
            if (other == segment || other == attached)
            {
                if (length != trace_count)
                {
                    return false;
                }
            }
            else
            {
                attached = other;
                length += nodes[other].size;
            }
        }
        return true;
    };

    bool changed = true;
    while (std::exchange(changed, false))
    {
        for (u32 cell : damaged)
        {
            if (g.tiles[cell] != Tile::Damaged)
            {
                continue;
            }
            auto& choices = options[cell];
            Tile choice = Tile::Damaged;
            for (u32 i = 0; i != shape_count; ++i)
            {
                if (!choices[i])
                {
                    continue;
                }
                if (fits(cell, i))
                {
                    choice = trace_shapes[i];
                }
                else
                {
                    choices.reset(i);
                    changed = true;
                }
            }
            assert(choices.any());
            if (choices.count() == 1)
            {
                g.tiles[cell] = choice;
                connect(cell, choice);
                changed = true;
            }
        }
    }
    return g.get_print_time();
};
