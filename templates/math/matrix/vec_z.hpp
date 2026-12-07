#pragma once

#include "math/matrix/matrix.hpp"

template <typename T, u32 R, u32 C>
    requires((R == 1 && C > 2) || (C == 1 && R > 2))
constexpr T& vec_z(Mat<T, R, C>& v) noexcept
{
    return v.rows[R == 1 ? 0 : 2][C == 1 ? 0 : 2];
}

template <typename T, u32 R, u32 C>
    requires((R == 1 && C > 2) || (C == 1 && R > 2))
constexpr const T& vec_z(const Mat<T, R, C>& v) noexcept
{
    return v.rows[R == 1 ? 0 : 2][C == 1 ? 0 : 2];
}
