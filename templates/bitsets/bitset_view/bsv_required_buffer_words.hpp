#pragma once

#include <cstddef>
#include <limits>

#include "bitsets/bitset_word.hpp"

template <BitsetWord Word>
[[nodiscard]] constexpr std::size_t bsv_required_buffer_words(
    std::size_t capacity) noexcept
{
    constexpr auto width = std::numeric_limits<Word>::digits;
    return capacity / width + (capacity % width != 0);
}
