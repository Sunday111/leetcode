#pragma once

#include <limits>

struct InvalidId
{
};

inline constexpr InvalidId kInvalidId{};

template <
    typename Tag,
    typename Repr_,
    Repr_ invalid_id = std::numeric_limits<Repr_>::max()>
class TaggedID
{
public:
    using Repr = Repr_;

private:
    [[gnu::always_inline]] explicit constexpr TaggedID(
        const Repr& value) noexcept
        : value_(value)
    {
    }

public:
    // NOLINTNEXTLINE
    [[gnu::always_inline]] constexpr TaggedID(InvalidId) noexcept
        : value_{invalid_id}
    {
    }

    [[gnu::always_inline]] constexpr TaggedID(const TaggedID&) noexcept =
        default;
    [[gnu::always_inline]] constexpr TaggedID(TaggedID&&) noexcept = default;
    [[gnu::always_inline]] constexpr TaggedID& operator=(
        const TaggedID&) noexcept = default;
    [[gnu::always_inline]] constexpr TaggedID& operator=(TaggedID&&) noexcept =
        default;

    [[gnu::always_inline]] static constexpr TaggedID FromValue(const Repr& repr)
    {
        return TaggedID(repr);
    }

    [[nodiscard, gnu::always_inline]] constexpr const Repr& GetValue()
        const noexcept
    {
        return value_;
    }

    [[nodiscard, gnu::always_inline]] constexpr bool IsValid() const noexcept
    {
        return value_ != invalid_id;
    }

    [[nodiscard, gnu::always_inline]] constexpr bool operator<=>(
        const TaggedID&) const noexcept = default;

private:
    Repr value_ = invalid_id;
};
