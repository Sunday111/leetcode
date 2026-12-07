#pragma once

#include "math/matrix/matrix.hpp"

template <typename U, typename T, u32 R, u32 C>
constexpr Mat<U, R, C> mat_cast(const Mat<T, R, C>& m) noexcept
{
    Mat<U, R, C> result{};
    for (u32 i = 0; i != R; ++i)
    {
        for (u32 j = 0; j != C; ++j)
        {
            result.rows[i][j] = static_cast<U>(m.rows[i][j]);
        }
    }
    return result;
}
