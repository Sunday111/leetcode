#pragma once

#include <type_traits>

#include "math/matrix/matrix.hpp"

template <typename T, u32 R, u32 C>
constexpr Mat<T, R, C> operator/(
    Mat<T, R, C> m,
    std::type_identity_t<T> scale) noexcept
{
    for (auto& row : m.rows)
    {
        for (auto& value : row) value /= scale;
    }
    return m;
}
