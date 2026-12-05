#pragma once

// The updated word and whether any bit changed.
template <typename Word>
struct UpdateResult
{
    Word word;
    bool changed;
};

// Sets every bit of `word` selected by `mask` to `value`.
template <bool value, typename Word>
[[nodiscard, gnu::always_inline]] constexpr UpdateResult<Word> assign_bits(
    Word word,
    Word mask) noexcept
{
    return {
        .word = static_cast<Word>(value ? word | mask : word & ~mask),
        .changed = (mask & word) != (mask & -Word{value}),
    };
}
