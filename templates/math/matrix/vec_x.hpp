#pragma once

#include "math/matrix/matrix.hpp"

template <typename T, u32 R, u32 C>
    requires((R == 1 && C > 0) || (C == 1 && R > 0))
constexpr T& vec_x(Mat<T, R, C>& v) noexcept
{
    return v.rows[0][0];
}

template <typename T, u32 R, u32 C>
    requires((R == 1 && C > 0) || (C == 1 && R > 0))
constexpr const T& vec_x(const Mat<T, R, C>& v) noexcept
{
    return v.rows[0][0];
}
