#pragma once

#include <cstddef>
#include <iterator>
#include <ranges>

#include "bitsets/bitset_word.hpp"
#include "bitsets/ctr_zero.hpp"
#include "bitsets/pop_lsb.hpp"
#include "integral_aliases.hpp"

// Yields the indices of set bits from least to most significant.
template <BitsetWord Word>
struct BitIndices : std::ranges::view_interface<BitIndices<Word>>
{
    Word mask;

    [[gnu::always_inline]] constexpr explicit BitIndices(Word bits) noexcept
        : mask(bits)
    {
    }

    struct Iterator
    {
        using value_type = u32;
        using difference_type = std::ptrdiff_t;

        Word bits;

        [[gnu::always_inline]] constexpr u32 operator*() const noexcept
        {
            return ctr_zero(bits);
        }

        [[gnu::always_inline]] constexpr Iterator& operator++() noexcept
        {
            bits = pop_lsb(bits);
            return *this;
        }

        constexpr void operator++(int) noexcept { ++*this; }

        [[gnu::always_inline]] constexpr bool operator==(
            std::default_sentinel_t) const noexcept
        {
            return !bits;
        }
    };

    [[gnu::always_inline]] constexpr Iterator begin() const noexcept
    {
        return {mask};
    }
    constexpr std::default_sentinel_t end() const noexcept { return {}; }
};
