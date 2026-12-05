#pragma once

// The updated word and whether any bit changed.
template <typename Word>
struct UpdateResult
{
    Word word;
    bool changed;
};

template <bool value, typename Word>
[[nodiscard, gnu::always_inline]] constexpr UpdateResult<Word> assign_bits(
    Word word,
    Word mask) noexcept
{
    const Word next = static_cast<Word>(value ? word | mask : word & ~mask);
    return {next, value ? next != word : (word & mask) != 0};
}
