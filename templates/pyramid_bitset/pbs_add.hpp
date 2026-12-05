#pragma once

#include "bitsets/bitset_view/bsv_set.hpp"
#include "pyramid_bitset/pbs_layer_view.hpp"
#include "pyramid_bitset/pbs_layers.hpp"

template <u32 capacity, typename Word>
[[gnu::always_inline]] constexpr bool pbs_add(
    const PyramidBitset<capacity, Word>& bits,
    typename PyramidBitset<capacity, Word>::ValueType v,
    bool condition = true) noexcept
{
    using B = PyramidBitset<capacity, Word>;
    bool added = false;
    pbs_for_each_layer<B>(
        [&] [[gnu::always_inline]] (auto layer) noexcept
        {
            const auto view = pbs_layer_view<layer>(bits);
            const bool changed = bsv_set<true>(view, v, condition).changed;
            if constexpr (layer == 0) added = changed;
            v >>= B::kShift;
        });
    return added;
}
