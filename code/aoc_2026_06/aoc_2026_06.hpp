#pragma once

#include <algorithm>
#include <cassert>
#include <charconv>
#include <limits>
#include <print>
#include <ranges>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

#include "integral_aliases.hpp"
#include "math/matrix/mat_adjugate.hpp"
#include "math/matrix/mat_cast.hpp"
#include "math/matrix/mat_det.hpp"
#include "math/matrix/mat_div.hpp"
#include "math/matrix/mat_mul.hpp"
#include "math/matrix/matrix.hpp"
#include "signed_integral_aliases.hpp"

using AdjacencyGraph = std::vector<std::vector<u32>>;

inline AdjacencyGraph parse_graph(std::string_view input)
{
    AdjacencyGraph graph;
    auto vertex = [&](std::string_view token)
    {
        token.remove_prefix(token.find_first_not_of(" \t"));
        u32 id{};
        [[maybe_unused]] const auto result =
            std::from_chars(token.data(), token.data() + token.size(), id);
        assert(result.ec == std::errc{});
        if (id >= graph.size()) graph.resize(id + 1);
        return id;
    };

    for (auto line : input | std::views::split('\n'))
    {
        std::string_view row(line);
        if (row.find_first_not_of(" \t\r") == row.npos) continue;
        const auto dash = row.find('-');
        assert(dash != row.npos);
        const u32 from = vertex(row.substr(0, dash));
        row.remove_prefix(dash + 1);
        if (row.find_first_not_of(" \t\r") == row.npos) continue;
        for (auto token : row | std::views::split(','))
        {
            const u32 to = vertex(std::string_view(token));
            graph[from].push_back(to);
            graph[to].push_back(from);
        }
    }
    return graph;
}

class FloydWarshall
{
public:
    static constexpr u32 unreachable = std::numeric_limits<u32>::max();

    explicit FloydWarshall(const AdjacencyGraph& graph)
        : routes(graph.size(), std::vector<Route>(graph.size()))
    {
        const u32 n = static_cast<u32>(graph.size());
        for (u32 from = 0; from != n; ++from)
        {
            for (u32 to : graph[from]) routes[from][to] = {1, to};
            routes[from][from] = {0, from};
        }

        for (u32 via = 0; via != n; ++via)
        {
            for (auto& row : routes)
            {
                const auto first = row[via];
                if (first.distance == unreachable) continue;
                for (u32 to = 0; to != n; ++to)
                {
                    const u32 second = routes[via][to].distance;
                    if (second == unreachable) continue;
                    const u32 length = first.distance + second;
                    if (length < row[to].distance)
                    {
                        row[to] = {length, first.next};
                    }
                }
            }
        }
    }

    u32 distance(u32 from, u32 to) const noexcept
    {
        return routes[from][to].distance;
    }

    std::vector<u32> shortest_path(u32 from, u32 to) const
    {
        const u32 length = distance(from, to);
        if (length == unreachable) return {};
        std::vector<u32> path;
        path.reserve(length + 1);
        path.push_back(from);
        while (from != to)
        {
            from = routes[from][to].next;
            path.push_back(from);
        }
        return path;
    }

private:
    struct Route
    {
        u32 distance = unreachable, next{};
    };

    std::vector<std::vector<Route>> routes;
};

inline static constexpr auto part1_old = [](std::string_view input) -> u32
{
    AdjacencyGraph adj = parse_graph(input);
    FloydWarshall fw(adj);

    u32 corners[4];
    {
        u32 next_corner = 0;
        u32 n = static_cast<u32>(adj.size());
        for (u32 i = 0; i != n; ++i)
        {
            if (adj[i].size() == 2)
            {
                corners[next_corner++] = i;
                if (next_corner == 4) break;
            }
        }
    }

    u32 x = corners[0];
    std::pair<u32, u32> t[3];
    for (u32 i = 0; i != 3; ++i)
    {
        u32 y = corners[i + 1];
        t[i] = {y, fw.distance(x, y)};
    }

    std::println("Corners: {}", corners);
    std::println("T: {}", t);

    std::ranges::sort(t, std::less{}, &std::pair<u32, u32>::second);
    std::println(
        "Corner: {}. Closest two: {}, {}. Diagonal: {}",
        x,
        t[0].first,
        t[1].first,
        t[2].first);

    std::println("Grid size: {}x{}", t[0].second + 1, t[1].second + 1);

    auto mid = [](auto& arg) -> u32
    {
        u32 n = static_cast<u32>(std::size(arg));
        return arg[n / 2];
    };

    auto p1 = fw.shortest_path(x, t[0].first);
    u32 m1 = mid(p1);
    std::println("p1. {} -> {}: {}. m1: {}", x, t[0].first, p1, m1);
    auto p2 = fw.shortest_path(t[1].first, t[2].first);
    u32 m2 = mid(p2);
    std::println("p2. {} -> {}: {}. m2: {}", t[1].first, t[2].first, p2, m2);
    auto p3 = fw.shortest_path(m1, m2);
    u32 m3 = mid(p3);
    std::println("p3. {} -> {}: {}. m3: {}", m1, m2, p3, m2);
    return m3;
};

inline static constexpr auto recover_grid = [](AdjacencyGraph adj)
{
    u32 corners[4];
    u32 num_corners = 0;
    {
        u32 n = static_cast<u32>(adj.size());
        for (u32 i = 0; i != n; ++i)
        {
            if (adj[i].size() == 2)
            {
                corners[num_corners++] = i;
                break;
            }
        }
    }

    std::vector<std::vector<u32>> g;

    // Fill the first row
    {
        std::vector<u32>& row = g.emplace_back();
        u32 last = corners[0], lastlast = ~u32{};
        row.push_back(last);
        do
        {
            auto& ways = adj[last];

            u32 o = 0;
            bool found = false;
            for (u32 x : ways)
            {
                if (x == lastlast) continue;
                if (found || adj[x].size() == 4)
                {
                    ways[o++] = x;
                }
                else
                {
                    row.push_back(x);
                    found = true;
                }
            }
            ways.resize(o);
            lastlast = last;
            last = row.back();
        } while (adj[last].size() != 2);

        auto& ways = adj[last];
        if (ways[0] == lastlast) std::swap(ways[0], ways[1]);
        ways.resize(1);

        corners[num_corners++] = row.back();
    }

    u32 w = static_cast<u32>(g[0].size());

    const auto vertices = std::ranges::count_if(adj, std::ranges::size);
    u32 h = static_cast<u32>(vertices) / w;
    g.reserve(h);

    while (g.size() < h)
    {
        auto& prev = g.back();
        auto& curr = g.emplace_back();
        curr.reserve(w);

        for (u32 x : prev)
        {
            curr.push_back(adj[x][0]);
        }

        u32 last = ~u32{};
        for (u32 i = 0; i != w; ++i)
        {
            auto& ways = adj[curr[i]];
            for (u32 t : ways)
            {
                if (t == last) continue;
                if (t == prev[i]) continue;
                if (i + 1 != w && t == curr[i + 1]) continue;
                ways[0] = t;
                break;
            }
            last = curr[i];
            ways.resize(1);
        }
    }

    return g;
};

inline static constexpr auto part1 = [](std::string_view input) -> u32
{
    auto g = recover_grid(parse_graph(input));
    return g[g.size() / 2][g[0].size() / 2];
};

inline static constexpr auto part2 = [](std::string_view input) -> Mat<i32, 3, 1>
{
    auto grid = recover_grid(parse_graph(input));
    const u32 h = grid.size() & ~u32{}, w = grid[0].size() & ~u32{};

    Mat<u32, 3> source{{{}, {}, {1, 1, 1}}};
    Mat<u32, 3, 1> q{};
    for (u32 y = 0; y != h; ++y)
    {
        for (u32 x = 0; x != w; ++x)
        {
            const u32 v = grid[y][x];
            if (v >= 1 && v <= 3)
            {
                source.rows[0][v - 1] = x;
                source.rows[1][v - 1] = y;
            }
            if (v == 2026) q = {x, y, 1};
        }
    }

    constexpr Mat<i32, 3> target{{{47, 29, 56}, {30, 59, 35}, {1, 1, 1}}};
    const auto a = mat_cast<i32>(source);
    const auto transform = mat_mul(target, mat_adjugate(a));
    return mat_mul(transform, mat_cast<i32>(q)) / mat_det(a);
};
