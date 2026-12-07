#pragma once

#include "math/matrix/matrix.hpp"

template <typename T, u32 R, u32 C>
constexpr Mat<T, R, C> operator-(Mat<T, R, C> a, const Mat<T, R, C>& b) noexcept
{
    for (u32 i = 0; i != R; ++i)
    {
        for (u32 j = 0; j != C; ++j) a.rows[i][j] -= b.rows[i][j];
    }
    return a;
}
