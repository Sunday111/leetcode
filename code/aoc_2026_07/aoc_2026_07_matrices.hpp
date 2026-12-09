#pragma once

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <functional>
#include <limits>
#include <memory>
#include <string_view>
#include <utility>
#include <vector>

#include "common.hpp"
#include "math/matrix/mat_mul.hpp"
#include "math/matrix/matrix.hpp"
#include "union_find.hpp"

constexpr u32 max_groups = 512;
using Matrix = Mat<double, max_groups>;
using Row = std::array<double, max_groups>;
constexpr double tolerance = 1e-12;

// Invert the active square block by Gauss-Jordan elimination with row pivoting.
inline auto mat_inv(Matrix& a, u32 n)
{
    auto inverse = std::make_unique<Matrix>();
    for (u32 i = 0; i != n; ++i)
    {
        inverse->rows[i][i] = 1;
    }
    for (u32 i = 0; i != n; ++i)
    {
        u32 pivot = i;
        for (u32 r = i + 1; r != n; ++r)
        {
            if (std::abs(a.rows[r][i]) > std::abs(a.rows[pivot][i]))
            {
                pivot = r;
            }
        }
        if (pivot != i)
        {
            std::swap(a.rows[i], a.rows[pivot]);
            std::swap(inverse->rows[i], inverse->rows[pivot]);
        }
        const double divisor = a.rows[i][i];
        assert(std::abs(divisor) > tolerance);
        for (u32 c = i; c != n; ++c)
        {
            a.rows[i][c] /= divisor;
        }
        for (u32 c = 0; c != n; ++c)
        {
            inverse->rows[i][c] /= divisor;
        }
        for (u32 r = 0; r != n; ++r)
        {
            const double factor = a.rows[r][i];
            if (r == i || is_zero(factor))
            {
                continue;
            }
            for (u32 c = i; c != n; ++c)
            {
                a.rows[r][c] -= factor * a.rows[i][c];
            }
            for (u32 c = 0; c != n; ++c)
            {
                inverse->rows[r][c] -= factor * inverse->rows[i][c];
            }
        }
    }
    return inverse;
}

inline Vec2i solve_dense_groups(
    OffsetGroups& alias,
    const std::vector<InstrBetween>& between,
    NodeId target_root,
    NodeId origin_root,
    Vec2i delta)
{
    struct Equation
    {
        std::array<u32, 3> roots;
        Mat<double, 2, 1> bias;
    };
    const u32 origin = origin_root.GetValue();
    std::vector<UnionFind<u32>::Node> nodes(alias.size());
    UnionFind<u32> components(nodes.data(), alias.size());
    std::vector<Equation> equations;
    for (const auto& rule : between)
    {
        const auto [m, x, y, bias] = midpoint_equation<double>(alias, rule);
        if (m == x && x == y)
        {
            continue;
        }
        std::array roots{m.GetValue(), x.GetValue(), y.GetValue()};
        // A known origin contributes zero and cannot connect two unknowns.
        const u32 first = *std::ranges::find_if_not(
            roots,
            std::bind_front(std::equal_to{}, origin));
        for (u32 id : roots)
        {
            if (id != origin)
            {
                components.merge(first, id);
            }
        }
        equations.push_back({roots, bias});
    }
    const u32 component = components.find(target_root.GetValue());
    std::vector<u32> column(alias.size(), max_groups);
    u32 n = 0;
    for (u32 id = 0; id != alias.size(); ++id)
    {
        if (components.find(id) == component)
        {
            column[id] = n++;
        }
    }
    assert(n <= max_groups);

    auto a = std::make_unique<Matrix>();
    auto echelon = std::make_unique<Matrix>();
    Mat<double, max_groups, 2> b{};
    std::vector<u32> pivots;
    for (const auto& [roots, bias] : equations)
    {
        if (std::ranges::all_of(
                roots,
                [&](u32 id) { return column[id] == max_groups; }))
        {
            continue;
        }
        Row row{};
        for (u32 i = 0; i != 3; ++i)
        {
            const u32 c = column[roots[i]];
            if (c != max_groups)
            {
                row[c] += i == 0 ? 2 : -1;
            }
        }
        // Select independent original equations to put in A.
        Row reduced = row;
        for (u32 p : pivots)
        {
            const double factor = reduced[p];
            if (is_zero(factor))
            {
                continue;
            }
            for (u32 j = 0; j != n; ++j)
            {
                reduced[j] -= factor * echelon->rows[p][j];
            }
            reduced[p] = 0;
        }
        u32 p = 0;
        for (u32 j = 1; j != n; ++j)
        {
            if (std::abs(reduced[j]) > std::abs(reduced[p]))
            {
                p = j;
            }
        }
        if (std::abs(reduced[p]) <= tolerance)
        {
            continue;
        }
        pivots.push_back(p);
        for (u32 j = 0; j != n; ++j)
        {
            echelon->rows[p][j] = reduced[j] / reduced[p];
        }
        std::ranges::copy(row, a->rows[p]);
        b.rows[p][0] = bias.rows[0][0];
        b.rows[p][1] = bias.rows[1][0];
    }

    // Give each free variable its own equation. Its chosen value is zero in B.
    for (u32 j = 0; j != n; ++j)
    {
        if (is_zero(echelon->rows[j][j]))
        {
            a->rows[j][j] = 1;
        }
    }
    const auto inverse = mat_inv(*a, n);
    const u32 target = column[target_root.GetValue()];
    Mat<double, 1, max_groups> weights{};
    for (u32 j = 0; j != n; ++j)
    {
        weights.rows[0][j] = inverse->rows[target][j];
        assert(
            (!is_zero(echelon->rows[j][j]) ||
             std::abs(weights.rows[0][j]) <= tolerance) &&
            "Cannot resolve target coordinates");
    }
    const auto xy = mat_mul(weights, b);
    auto coordinate = [](double v)
    {
        const double rounded = std::round(v);
        assert(std::abs(v - rounded) < 1e-6);
        assert(
            rounded >= std::numeric_limits<i32>::min() &&
            rounded <= std::numeric_limits<i32>::max());
        return static_cast<i32>(rounded);
    };
    return {
        coordinate(xy.rows[0][0] + delta.rows[0][0]),
        coordinate(xy.rows[0][1] + delta.rows[1][0])};
}

inline Vec2i solve_dense(std::string_view input, std::string_view target)
{
    return solve_coordinates(input, target, solve_dense_groups);
}
