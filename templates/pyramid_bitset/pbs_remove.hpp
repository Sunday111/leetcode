#pragma once

#include "bitsets/bitset_view/bsv_set.hpp"
#include "pyramid_bitset/pbs_layer_view.hpp"
#include "pyramid_bitset/pbs_layers.hpp"

template <u32 capacity, typename Word>
[[gnu::always_inline]] constexpr bool pbs_remove(
    const PyramidBitset<capacity, Word>& bits,
    typename PyramidBitset<capacity, Word>::ValueType v,
    bool condition = true) noexcept
{
    using B = PyramidBitset<capacity, Word>;
    bool prev_empty = condition, removed = false;
    pbs_for_each_layer<B>(
        [&]<size_t layer> [[gnu::always_inline]] (
            std::integral_constant<size_t, layer>) noexcept
        {
            const auto view = pbs_layer_view<layer>(bits);
            const auto [word, changed] = bsv_set<false>(view, v, prev_empty);
            removed |= changed & !layer;
            prev_empty = word == 0;
            v >>= B::kShift;
        });

    return removed;
}
