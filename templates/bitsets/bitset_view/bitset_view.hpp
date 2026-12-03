#pragma once

#include <cstddef>

#include "bitsets/bitset_word.hpp"
#include "dynamic_extent.hpp"
#include "integral_aliases.hpp"

template <BitsetWord Word, std::size_t extent = kDynamicExtent>
struct BitsetView
{
    Word* words;
    static constexpr std::size_t capacity = extent;
};

template <BitsetWord Word>
struct BitsetView<Word, kDynamicExtent>
{
    Word* words;
    std::size_t capacity;
};

template <BitsetWord Word>
BitsetView(Word*, u64 = 0) -> BitsetView<Word>;
