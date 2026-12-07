#pragma once

#include "math/matrix/matrix.hpp"

template <typename T>
constexpr T mat_det(const Mat<T, 2>& m) noexcept
{
    const auto& [a, b] = m.rows;
    return a[0] * b[1] - a[1] * b[0];
}

template <typename T>
constexpr T mat_det(const Mat<T, 3>& m) noexcept
{
    const auto& [a, b, c] = m.rows;
    return a[0] * (b[1] * c[2] - b[2] * c[1]) +
           a[1] * (b[2] * c[0] - b[0] * c[2]) +
           a[2] * (b[0] * c[1] - b[1] * c[0]);
}
