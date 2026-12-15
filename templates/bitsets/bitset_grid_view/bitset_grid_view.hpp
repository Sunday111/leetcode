#pragma once

#include "bitsets/bitset_view/bitset_view.hpp"  // IWYU pragma: export

template <BitsetWord Word, u64 extent = kDynamicExtent>
struct BitsetGridView
{
    BitsetView<Word, extent> bits;
    u32 width;
};
