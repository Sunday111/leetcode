#pragma once

#include <type_traits>

#include "math/matrix/matrix.hpp"

template <typename T, u32 R, u32 C>
constexpr Mat<T, R, C> operator*(
    Mat<T, R, C> m,
    std::type_identity_t<T> scale) noexcept
{
    for (auto& row : m.rows)
    {
        for (auto& value : row) value *= scale;
    }
    return m;
}

template <typename T, u32 R, u32 K, u32 C>
constexpr Mat<T, R, C> operator*(
    const Mat<T, R, K>& a,
    const Mat<T, K, C>& b) noexcept
{
    Mat<T, R, C> result{};
    for (u32 i = 0; i != R; ++i)
    {
        for (u32 k = 0; k != K; ++k)
        {
            for (u32 j = 0; j != C; ++j)
            {
                result.rows[i][j] += a.rows[i][k] * b.rows[k][j];
            }
        }
    }
    return result;
}
