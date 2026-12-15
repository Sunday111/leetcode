#pragma once

#include "bitsets/bitset_grid_view/bitset_grid_view.hpp"  // IWYU pragma: export
#include "bitsets/bitset_view/bsv_get.hpp"

template <BitsetWord Word, u64 extent>
[[nodiscard, gnu::always_inline]] constexpr bool
bsgv_get(BitsetGridView<Word, extent> grid, u32 row, u32 col) noexcept
{
    return bsv_get(grid.bits, u64{row} * grid.width + col);
}
