#pragma once

#include "bitsets/bitset_word.hpp"
#include "integral_aliases.hpp"

template <BitsetWord Word>
[[nodiscard, gnu::always_inline]] constexpr u32 popcnt(Word word) noexcept
{
    return static_cast<u32>(__builtin_popcountg(word));  // NOLINT
}
