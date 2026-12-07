#pragma once

#include "math/matrix/matrix.hpp"

template <typename T, u32 R, u32 C>
    requires(R == 1 || C == 1)
constexpr T vec_dot(const Mat<T, R, C>& a, const Mat<T, R, C>& b) noexcept
{
    T result{};
    for (u32 i = 0; i != R; ++i)
    {
        for (u32 j = 0; j != C; ++j) result += a.rows[i][j] * b.rows[i][j];
    }
    return result;
}
