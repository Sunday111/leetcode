#pragma once

#include <cstddef>

#include "bitsets/assign_bits.hpp"
#include "bitsets/bitset_word.hpp"

template <BitsetWord Word>
[[nodiscard, gnu::always_inline]] constexpr UpdateResult<Word> clear_bit(
    Word word,
    std::size_t index,
    bool condition = true) noexcept
{
    const Word mask = static_cast<Word>(Word{condition} << index);
    return assign_bits<false>(word, mask);
}
