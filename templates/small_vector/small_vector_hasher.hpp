#pragma once

#include <functional>

#include "small_vector/small_vector.hpp"

template <typename T, typename Hash = std::hash<T>>
struct SmallVectorHasher
{
    template <u32 capacity>
    u64 operator()(const SmallVector<T, capacity>& v) const
    {
        u64 seed = v.count;
        for (u32 i = 0; i != v.count; ++i)
        {
            seed ^= Hash{}(v.values[i]) + 0x9e3779b97f4a7c15ULL + (seed << 6) +
                    (seed >> 2);
        }
        return seed;
    }
};
