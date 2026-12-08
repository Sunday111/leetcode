#pragma once

#include <format>
#include <string>

#include "math/matrix/matrix.hpp"

template <typename T, u32 R, u32 C>
std::string mat_to_string(const Mat<T, R, C>& m)
{
    return std::format("{}", m.rows);
}
