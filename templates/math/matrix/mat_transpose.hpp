#pragma once

#include "math/matrix/matrix.hpp"

template <typename T, u32 R, u32 C>
constexpr Mat<T, C, R> mat_transpose(const Mat<T, R, C>& m) noexcept
{
    Mat<T, C, R> result{};
    for (u32 i = 0; i != R; ++i)
    {
        for (u32 j = 0; j != C; ++j) result.rows[j][i] = m.rows[i][j];
    }
    return result;
}
