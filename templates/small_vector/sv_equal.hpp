#pragma once

#include <algorithm>

#include "small_vector/small_vector.hpp"

template <typename T, u32 capacity>
constexpr bool operator==(
    const SmallVector<T, capacity>& a,
    const SmallVector<T, capacity>& b)
{
    return a.count == b.count &&
           std::equal(a.values, a.values + a.count, b.values);
}
