#pragma once

#include <concepts>
#include <limits>
#include <numeric>
#include <tuple>
#include <type_traits>

#include "bitsets/bitset_word.hpp"
#include "integral_aliases.hpp"

template <BitsetWord Word, u32... Bits>
    requires(
        sizeof...(Bits) != 0 && ((Bits > 0) && ...) &&
        (u64{} + ... + Bits) <= std::numeric_limits<Word>::digits)
struct Packed
{
    Word value;

    static consteval Word mask(u32 bits) noexcept
    {
        return std::numeric_limits<Word>::max() >>
               (std::numeric_limits<Word>::digits - bits);
    }
};

// Store the low bits of each value, starting at the least significant bit.
template <BitsetWord Word, u32... Bits>
[[nodiscard]] constexpr Packed<Word, Bits...> pack(
    std::integral auto... values) noexcept
    requires(sizeof...(Bits) == sizeof...(values))
{
    Packed<Word, Bits...> result{};
    u32 shift = 0;
    ((result.value |= (static_cast<Word>(values) & result.mask(Bits)) << shift,
      shift += Bits),
     ...);
    return result;
}

template <u32 I, BitsetWord Word, u32... Bits>
    requires(I < sizeof...(Bits))
[[nodiscard]] constexpr Word get(const Packed<Word, Bits...>& p) noexcept
{
    constexpr u32 widths[]{Bits...};
    constexpr u32 shift = std::accumulate(widths, widths + I, 0u);
    return (p.value >> shift) & p.mask(widths[I]);
}

template <BitsetWord Word, u32... Bits>
struct std::tuple_size<Packed<Word, Bits...>>  // NOLINT
    : std::integral_constant<decltype(sizeof...(Bits)), sizeof...(Bits)>
{
};

template <auto I, BitsetWord Word, u32... Bits>
    requires(I < sizeof...(Bits))
struct std::tuple_element<I, Packed<Word, Bits...>>  // NOLINT
{
    using type = Word;
};
