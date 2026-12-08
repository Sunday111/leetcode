#pragma once

#include <concepts>

#include "integral_aliases.hpp"

template <typename T, u32 R, u32 C = R>
struct Mat
{
    static_assert(R && C);
    T rows[R][C];
    friend constexpr auto operator<=>(const Mat&, const Mat&) = default;
};

template <typename T, u32 R, u32 C>
    requires(R == 1 || C == 1)
struct Mat<T, R, C>
{
    static_assert(R && C);
    T rows[R][C];

    constexpr Mat() = default;

    constexpr Mat(const Mat&) = default;
    constexpr Mat& operator=(const Mat&) = default;

    template <typename... U>
        requires(
            C == 1 && sizeof...(U) == R && (std::convertible_to<U, T> && ...))
    explicit(sizeof...(U) == 1) constexpr Mat(U... values)
        : rows{{static_cast<T>(values)}...}
    {
    }

    template <typename... U>
        requires(
            R == 1 && C != 1 && sizeof...(U) == C &&
            (std::convertible_to<U, T> && ...))
    explicit(sizeof...(U) == 1) constexpr Mat(U... values)
        : rows{{static_cast<T>(values)...}}
    {
    }

    friend constexpr auto operator<=>(const Mat&, const Mat&) = default;
};

template <typename T, typename... U>
Mat(T, U...) -> Mat<T, 1 + sizeof...(U), 1>;
