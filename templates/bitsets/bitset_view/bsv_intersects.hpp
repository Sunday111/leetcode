#pragma once

#include <cassert>
#include <concepts>
#include <type_traits>

#include "bitsets/bitset_view/bitset_view.hpp"  // IWYU pragma: export

template <
    BitsetWord LWord,
    std::size_t lhs_extent,
    BitsetWord RWord,
    std::size_t rhs_extent>
    requires std::same_as<std::remove_cv_t<LWord>, std::remove_cv_t<RWord>> &&
             (lhs_extent == rhs_extent || lhs_extent == kDynamicExtent ||
              rhs_extent == kDynamicExtent)
[[nodiscard, gnu::always_inline]] constexpr bool bsv_intersects(
    BitsetView<LWord, lhs_extent> lhs,
    BitsetView<RWord, rhs_extent> rhs) noexcept
{
    assert(lhs.capacity == rhs.capacity);
    using Word = std::remove_cv_t<LWord>;
    constexpr auto width = sizeof(Word) * 8;
    const auto full_words = lhs.capacity / width;
    Word overlap = 0;
    for (std::size_t i = 0; i != full_words; ++i)
    {
        overlap |= lhs.words[i] & rhs.words[i];
    }
    if (const auto tail = lhs.capacity % width; tail)
    {
        const Word mask = static_cast<Word>((Word{1} << tail) - 1);
        overlap |= lhs.words[full_words] & rhs.words[full_words] & mask;
    }
    return overlap != 0;
}
