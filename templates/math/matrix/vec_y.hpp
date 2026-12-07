#pragma once

#include "math/matrix/matrix.hpp"

template <typename T, u32 R, u32 C>
    requires((R == 1 && C > 1) || (C == 1 && R > 1))
constexpr T& vec_y(Mat<T, R, C>& v) noexcept
{
    return v.rows[R == 1 ? 0 : 1][C == 1 ? 0 : 1];
}

template <typename T, u32 R, u32 C>
    requires((R == 1 && C > 1) || (C == 1 && R > 1))
constexpr const T& vec_y(const Mat<T, R, C>& v) noexcept
{
    return v.rows[R == 1 ? 0 : 1][C == 1 ? 0 : 1];
}
