#pragma once

#include "integral_aliases.hpp"
#include "uint_for_value.hpp"

template <typename T, u32 capacity>
struct SmallVector
{
    T values[capacity ? capacity : 1];
    UintForValue<capacity> count{};
};
