#pragma once

#include <type_traits>

#include "bitsets/bitset_grid_view/bitset_grid_view.hpp"  // IWYU pragma: export
#include "bitsets/bitset_view/bsv_set.hpp"

template <bool value, BitsetWord Word, u64 extent>
    requires(!std::is_const_v<Word>)
[[gnu::always_inline]] constexpr UpdateResult<Word> bsgv_set(
    BitsetGridView<Word, extent> grid,
    u32 row,
    u32 col,
    bool condition = true) noexcept
{
    return bsv_set<value>(grid.bits, u64{row} * grid.width + col, condition);
}
