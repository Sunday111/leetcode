#pragma once

#include <cassert>
#include <cmath>
#include <limits>
#include <map>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

#include "common.hpp"
#include "math/matrix/mat_cast.hpp"
#include "math/matrix/mat_mul.hpp"
#include "math/matrix/mat_sub.hpp"

using Vec2f = Mat<float, 2, 1>;

inline Vec2i grid_position(Vec2f rhs)
{
    auto coordinate = [](float value)
    {
        assert(static_cast<double>(value) >= std::numeric_limits<i32>::min());
        assert(static_cast<double>(value) <= std::numeric_limits<i32>::max());
        assert(!std::islessgreater(value, std::trunc(value)));
        return static_cast<i32>(value);
    };
    return {coordinate(rhs.rows[0][0]), coordinate(rhs.rows[1][0])};
}

// Each row relates group positions, with one right-hand side per coordinate.
struct CoordinateEquation
{
    std::map<u32, float> terms;
    Vec2f rhs{};

    void add(u32 id, float coefficient)
    {
        auto& term = terms[id];
        term += coefficient;
        if (is_zero(term)) terms.erase(id);
    }

    // Eliminate leading variables whose pivot rows are already known.
    void reduce(const std::map<u32, CoordinateEquation>& pivots)
    {
        while (!terms.empty())
        {
            const auto& [id, coefficient] = *terms.begin();
            auto it = pivots.find(id);
            if (it == pivots.end()) break;
            const auto& row = it->second;
            const float factor = coefficient / row.terms.begin()->second;
            terms.erase(terms.begin());
            for (const auto& [variable, weight] :
                 row.terms | std::views::drop(1))
            {
                add(variable, -factor * weight);
            }
            rhs = rhs - row.rhs * factor;
        }
    }
};

inline Vec2i solve_sparse_groups(
    OffsetGroups& alias,
    const std::vector<InstrBetween>& between,
    NodeId target_root,
    NodeId origin_root,
    Vec2i delta)
{
    std::map<u32, CoordinateEquation> pivots;
    for (const auto& rule : between)
    {
        const auto [m, x, y, bias] = midpoint_equation<float>(alias, rule);
        CoordinateEquation row;
        row.add(m.GetValue(), 2);
        row.add(x.GetValue(), -1);
        row.add(y.GetValue(), -1);
        row.rhs = bias;
        row.reduce(pivots);
        if (!row.terms.empty())
        {
            pivots.emplace(row.terms.begin()->first, std::move(row));
        }
        else
        {
            assert(is_zero(row.rhs.rows[0][0]) && is_zero(row.rhs.rows[1][0]));
        }
    }

    // Reduce target - origin directly, so unrelated free variables can remain.
    CoordinateEquation query;
    query.add(origin_root.GetValue(), 1);
    query.add(target_root.GetValue(), -1);
    query.rhs = mat_cast<float>(delta);
    query.reduce(pivots);
    assert(query.terms.empty() && "Cannot resolve target coordinates");
    return grid_position(query.rhs);
}

inline Vec2i solve_sparse(std::string_view input, std::string_view target)
{
    return solve_coordinates(input, target, solve_sparse_groups);
}
