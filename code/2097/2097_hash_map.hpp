#pragma once

#include <bit>
#include <cstring>

#include "integral_aliases.hpp"

template <typename Id, u32 capacity = 0>
class HashMap
{
    Id* table;
    u32* keys;
    u32 mask, count = 0;

public:
    [[gnu::always_inline]] HashMap(Id* slots, u32* labels, u32 size) noexcept
        : table(slots),
          keys(labels),
          mask(size - 1)
    {
        std::memset(table, 0, size * sizeof(Id));
    }

    [[gnu::always_inline]] u32 size() const noexcept { return count; }
    [[gnu::always_inline]] u32 key(u32 id) const noexcept { return keys[id]; }

    [[gnu::always_inline]] u32 get_or_add(u32 label) noexcept
    {
        const u32 hash =
            static_cast<u32>((u64{label} * 0x9e3779b97f4a7c15ULL) >> 32);
        u32 i = capacity ? static_cast<u32>((u64{hash} * capacity) >> 32)
                         : (hash + 1) & mask;

        for (;;)
        {
            auto& slot = table[i];
            if (!slot)
            {
                keys[count] = label;
                slot = static_cast<Id>(++count);
                return count - 1;
            }
            if (keys[slot - 1] == label) return slot - 1;
            if constexpr (capacity)
            {
                if (++i == capacity) i = 0;
            }
            else
            {
                i = (i + 1) & mask;
            }
        }
    }
};

template <u32 max_keys>
[[gnu::always_inline]] inline auto make_hash_map(u32 n) noexcept
{
    static u32 table[std::bit_ceil(2 * max_keys)], keys[max_keys];
    return HashMap<u32>(table, keys, std::bit_ceil(2 * n));
}
