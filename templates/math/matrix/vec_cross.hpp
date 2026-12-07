#pragma once

#include "math/matrix/vec_x.hpp"
#include "math/matrix/vec_y.hpp"
#include "math/matrix/vec_z.hpp"

template <typename T, u32 R, u32 C>
    requires((R == 2 && C == 1) || (R == 1 && C == 2))
constexpr T vec_cross(const Mat<T, R, C>& a, const Mat<T, R, C>& b) noexcept
{
    return vec_x(a) * vec_y(b) - vec_y(a) * vec_x(b);
}

template <typename T, u32 R, u32 C>
    requires((R == 3 && C == 1) || (R == 1 && C == 3))
constexpr Mat<T, R, C> vec_cross(
    const Mat<T, R, C>& a,
    const Mat<T, R, C>& b) noexcept
{
    return {
        vec_y(a) * vec_z(b) - vec_z(a) * vec_y(b),
        vec_z(a) * vec_x(b) - vec_x(a) * vec_z(b),
        vec_x(a) * vec_y(b) - vec_y(a) * vec_x(b)};
}
