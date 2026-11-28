#pragma once

#include <cassert>
#include <concepts>
#include <type_traits>

#include "bitsets/bitset_view/bitset_view.hpp"  // IWYU pragma: export

template <
    BitsetWord Word,
    std::size_t dst_extent,
    BitsetWord SrcWord,
    std::size_t src_extent>
    requires std::same_as<Word, std::remove_const_t<SrcWord>> &&
             (dst_extent == src_extent || dst_extent == kDynamicExtent ||
              src_extent == kDynamicExtent)
[[gnu::always_inline]] constexpr void bsv_inplace_or(
    BitsetView<Word, dst_extent> dst,
    BitsetView<SrcWord, src_extent> src) noexcept
{
    assert(dst.capacity == src.capacity);
    constexpr auto width = sizeof(Word) * 8;
    const auto full_words = dst.capacity / width;
    for (std::size_t i = 0; i != full_words; ++i)
    {
        dst.words[i] |= src.words[i];
    }
    if (const auto tail = dst.capacity % width; tail)
    {
        const Word mask = static_cast<Word>((Word{1} << tail) - 1);
        dst.words[full_words] |= src.words[full_words] & mask;
    }
}
