#pragma once

#include <concepts>

// Branchless integer swap.
inline static constexpr auto swp =
    []<std::integral Int> [[gnu::always_inline]] (
        Int& a,
        Int& b,
        bool condition = true) noexcept
{
    Int mask = static_cast<Int>(static_cast<Int>(a ^ b) & -Int{condition});
    a ^= mask, b ^= mask;
};
