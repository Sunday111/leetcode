#pragma once

#include <cassert>
#include <type_traits>
#include <utility>

#include "small_vector/small_vector.hpp"

template <typename T, u32 capacity>
constexpr void sv_push(
    SmallVector<T, capacity>& v,
    std::type_identity_t<T> value)
{
    assert(v.count < capacity);
    v.values[v.count] = std::move(value);
    ++v.count;
}
