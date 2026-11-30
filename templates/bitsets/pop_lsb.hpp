#pragma once

#include "bitsets/bitset_word.hpp"

template <BitsetWord Word>
[[nodiscard, gnu::always_inline]] constexpr Word pop_lsb(
    Word word,
    bool condition = true) noexcept
{
    return static_cast<Word>(word & (word - Word{condition}));
}
