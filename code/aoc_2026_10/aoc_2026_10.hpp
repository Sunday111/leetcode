#pragma once

#include <algorithm>
#include <cassert>
#include <functional>
#include <iterator>
#include <queue>
#include <span>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

#include "bitsets/bitset_view/bsv_get.hpp"
#include "bitsets/bitset_view/bsv_required_buffer_words.hpp"
#include "bitsets/bitset_view/bsv_set.hpp"
#include "cast/cast.hpp"
#include "int_if.hpp"
#include "integral_aliases.hpp"
#include "minmax/upd_max.hpp"
#include "namespaces.hpp"
#include "small_vector/small_vector.hpp"
#include "small_vector/small_vector_hasher.hpp"
#include "small_vector/sv_equal.hpp"
#include "small_vector/sv_push.hpp"

struct Grid
{
    u32 width{}, height{};
    std::vector<u64> bitset;

    constexpr u16 to_idx(u32 x, u32 y) const noexcept
    {
        return (y * width + x) & 0xFFFF;
    }

    auto bits(this auto& self) noexcept
    {
        return BitsetView{self.bitset.data(), u64{self.width} * self.height};
    }

    bool is_obstacle(u32 cell) const noexcept { return !bsv_get(bits(), cell); }
};

using Region = std::tuple<Grid, std::vector<u16>, std::vector<u16>>;

inline static constexpr auto parse_regions = [](std::string_view input)
{
    std::vector<Region> regions;
    bool new_region = true;
    for (auto chars : input | stdv::split('\n'))
    {
        std::string_view line{chars};
        if (line.ends_with('\r')) line.remove_suffix(1);
        if (line.empty())
        {
            new_region = true;
            continue;
        }
        if (new_region)
        {
            regions.emplace_back();
            new_region = false;
        }
        auto& [grid, robots, shelters] = regions.back();
        assert(line.size() <= 256 && grid.height < 256);
        if (!grid.height) grid.width = cast<u32>(line.size());
        assert(line.size() == grid.width);

        const u32 y = grid.height++;
        const u64 cells = u64{grid.height} * grid.width;
        grid.bitset.resize(bsv_required_buffer_words<u64>(cells));
        for (u32 x = 0; x != grid.width; ++x)
        {
            const char glyph = line[x];
            if (glyph == '#') continue;
            const u16 cell = grid.to_idx(x, y);
            if (glyph == '@')
            {
                robots.push_back(cell);
            }
            else if (glyph == 'S')
            {
                shelters.push_back(cell);
            }
            else
            {
                assert(glyph == '.');
            }
            bsv_set<true>(grid.bits(), cell);
        }
    }
    return regions;
};

struct Graph
{
    inline static constexpr u8 left = 0, right = 1, up = 2, down = 3;
    inline static constexpr u8 masks[]{
        1u << left,
        1u << right,
        1u << up,
        1u << down};
    const Grid& grid;
    std::vector<u8> edges;
    const u32 offset[4]{0u - 1, 1, 0u - grid.width, grid.width};

    u8 neighbour_mask(u32 cell) const noexcept
    {
        if (grid.is_obstacle(cell)) return 0;
        const u32 x = cell % grid.width;
        const auto edge = [&](u8 dir, bool in_bounds)
        {
            return iif(
                in_bounds && !grid.is_obstacle(cell + offset[dir]),
                masks[dir],
                0);
        };
        return edge(left, x != 0) | edge(right, x + 1 < grid.width) |
               edge(up, cell >= grid.width) |
               edge(down, cell + grid.width < edges.size());
    }

    std::vector<u32> distances_from(std::span<const u16> starts) const
    {
        std::vector<u32> distances(edges.size(), ~u32{});
        std::queue<u32> queue;
        for (u16 cell : starts)
        {
            if (grid.is_obstacle(cell)) continue;
            distances[cell] = 0;
            queue.push(cell);
        }
        while (!queue.empty())
        {
            const u32 cell = queue.front();
            queue.pop();
            for (u8 dir = 0; dir != std::size(offset); ++dir)
            {
                if (!(edges[cell] & masks[dir])) continue;
                const u32 next = cell + offset[dir];
                if (distances[next] != ~u32{}) continue;
                distances[next] = distances[cell] + 1;
                queue.push(next);
            }
        }
        return distances;
    }
};

inline Graph make_graph(const Grid& grid)
{
    Graph graph{grid, std::vector<u8>(u64{grid.width} * grid.height)};
    for (u32 cell = 0; cell != graph.edges.size(); ++cell)
    {
        graph.edges[cell] = graph.neighbour_mask(cell);
    }
    return graph;
}

inline static constexpr auto part1 = [](std::string_view input) -> u64
{
    u64 total = 1;
    for (const auto& [grid, robots, shelters] : parse_regions(input))
    {
        const auto distances = make_graph(grid).distances_from(shelters);
        u64 sum = 0;
        for (u16 p : robots) sum += distances[p];
        total *= sum;
    }
    return total;
};

inline static constexpr auto part2 = [](std::string_view input) -> u64
{
    u64 total = 1;
    using Node = SmallVector<u16, 12>;
    std::unordered_map<Node, u32, SmallVectorHasher<u16>> best;
    std::vector<std::tuple<Node, u32, u32>> queue;
    for (const auto& [grid, robots, shelters] : parse_regions(input))
    {
        const auto graph = make_graph(grid);
        const u32 nr = robots.size() & ~u32{};
        if (shelters.size() != nr) return 0;

        std::vector<std::vector<u32>> to_target;
        to_target.reserve(nr);
        Node start{};
        for (u32 i = 0; i != nr; ++i)
        {
            to_target.emplace_back(
                graph.distances_from(std::span{shelters}.subspan(i, 1)));
            sv_push(start, robots[i]);
        }

        best.clear();
        best.emplace(start, 0);
        queue.clear();
        queue.push_back({start, 0, ~u32{}});

        auto heap_op = [&]<typename Op>(Op&& op)
        {
            std::forward<Op>(op)(
                queue,
                std::greater{},
                [](const auto& e)
                { return std::make_tuple(std::get<2>(e), ~std::get<1>(e)); });
        };

        const auto step = [&](u16 cell, u8 dir) -> u16
        {
            return (cell + iif(graph.edges[cell] & Graph::masks[dir],
                               graph.offset[dir],
                               0u)) &
                   0xFFFF;
        };
        while (!queue.empty())
        {
            heap_op(stdr::pop_heap);
            auto [state, dist, estimate] = queue.back();
            queue.pop_back();
            if (dist != best.find(state)->second) continue;
            if (estimate == dist)
            {
                total *= dist;
                break;
            }

            ++dist;
            for (u8 dir = 0; dir != std::size(graph.offset); ++dir)
            {
                Node next{};
                u32 remaining = 0;
                for (u32 i = 0; i != nr; ++i)
                {
                    const auto p = step(state.values[i], dir);
                    sv_push(next, p);
                    upd_max(remaining, to_target[i][p]);
                }
                if (auto [it, fresh] = best.try_emplace(next, dist);
                    fresh || dist < it->second)
                {
                    it->second = dist;
                    queue.push_back({next, dist, dist + remaining});
                    heap_op(stdr::push_heap);
                }
            }
        }
    }
    return total;
};
