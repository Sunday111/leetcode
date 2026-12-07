#pragma once

#include "math/matrix/matrix.hpp"

template <typename T>
constexpr Mat<T, 2> mat_adjugate(const Mat<T, 2>& m) noexcept
{
    const auto& [a, b] = m.rows;
    return {{{b[1], -a[1]}, {-b[0], a[0]}}};
}

template <typename T>
constexpr Mat<T, 3> mat_adjugate(const Mat<T, 3>& m) noexcept
{
    const auto& [a, b, c] = m.rows;
    return {
        {{b[1] * c[2] - b[2] * c[1],
          c[1] * a[2] - c[2] * a[1],
          a[1] * b[2] - a[2] * b[1]},
         {b[2] * c[0] - b[0] * c[2],
          c[2] * a[0] - c[0] * a[2],
          a[2] * b[0] - a[0] * b[2]},
         {b[0] * c[1] - b[1] * c[0],
          c[0] * a[1] - c[1] * a[0],
          a[0] * b[1] - a[1] * b[0]}}};
}
