#pragma once

#include <functional>

#include "math/matrix/matrix.hpp"

struct MatrixHash
{
    template <typename T, u32 R, u32 C>
    u64 operator()(const Mat<T, R, C>& matrix) const
    {
        u64 seed = 0;
        for (const auto& row : matrix.rows)
        {
            for (const auto& value : row)
            {
                seed ^= std::hash<T>{}(value) + 0x9e3779b97f4a7c15ULL +
                        (seed << 6) + (seed >> 2);
            }
        }
        return seed;
    }
};
