#include <array>
#include <bit>
#include <utility>
#include <vector>

#include "bitsets/bitset_view/bsv_fill.hpp"
#include "bitsets/bitset_view/bsv_get.hpp"
#include "bitsets/bitset_view/bsv_set.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"
#include "swap_if_greater.hpp"

namespace chained_hash_map
{
struct Storage
{
    static constexpr u32 kCapacity = std::bit_ceil(2u * 100'001);
    struct Entry
    {
        int key;
        u32 next;
    };
    inline static Entry entries[100'000];
    inline static u32 heads[kCapacity];
    inline static u64 bits[kCapacity / 64];
};

template <u32 capacity>
struct HashMap : private Storage
{
    BitsetView<u64, capacity> used{bits};
    HashMap() noexcept { clear(); }
    [[gnu::always_inline]] void clear() noexcept { bsv_fill<false>(used); }

    u32 get_or_add(int key, u32 id) const noexcept
    {
        u32 bucket =
            ((u64{static_cast<u32>(key)} * 0x9e3779b97f4a7c15ULL) >> 32) &
            (capacity - 1);
        u32 head = 0;
        if (bsv_get(used, bucket))
        {
            head = heads[bucket];
            u32 p = head;
            do
            {
                if (entries[p - 1].key == key) return p - 1;
                p = entries[p - 1].next;
            } while (p);
        }
        entries[id] = {key, head};
        heads[bucket] = id + 1;
        bsv_set<true>(used, bucket);
        return id;
    }
};

}  // namespace chained_hash_map

struct LC_SOLUTION_NAME(_chained_hash_map)
{
    // Roots store the negative component size. Other nodes store their parent.
    inline static int parent_or_size[100'000];

    static u32 root(u32 id) noexcept
    {
        while (parent_or_size[id] >= 0)
        {
            const u32 parent = static_cast<u32>(parent_or_size[id]);
            if (parent_or_size[parent] < 0) return parent;
            id = static_cast<u32>(parent_or_size[id] = parent_or_size[parent]);
        }
        return id;
    }
    template <u32 capacity>
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 impl(std::vector<std::vector<int>>& points) noexcept
    {
        const u32 n = static_cast<u32>(points.size());
        u32 g = n;
        const auto* rows = points.data();
        chained_hash_map::HashMap<capacity> map;
        for (u32 id = 0; id != n && g > 2; ++id)
        {
            u32 first = map.get_or_add(*rows[id].begin(), id);
            if (first == id)
            {
                parent_or_size[id] = -1;
            }
            else
            {
                parent_or_size[id] = static_cast<int>(first);
                --parent_or_size[first];
                --g;
            }
        }
        if (g <= 2) return g;
        map.clear();
        for (u32 id = 0; id != n && g > 2; ++id)
        {
            u32 first = map.get_or_add(*(rows[id].begin() + 1), id);
            if (first == id) continue;
            u32 a = root(id), b = root(first);
            if (a == b) continue;
            if (parent_or_size[a] > parent_or_size[b]) std::swap(a, b);
            parent_or_size[a] += parent_or_size[b];
            parent_or_size[b] = static_cast<int>(a);
            --g;
        }
        return g;
    }

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 count_activated(u32 n) noexcept
    {
        u32 two_biggest[2]{0, 0};
        for (u32 id = 0; id != n; ++id)
        {
            if (parent_or_size[id] < 0)
            {
                u32 sz = static_cast<u32>(-parent_or_size[id]);
                swap_if_greater(sz, two_biggest[0]);
                swap_if_greater(two_biggest[0], two_biggest[1]);
            }
        }
        return two_biggest[0] + two_biggest[1] + 1u;
    }

    static u32 maxActivated(std::vector<std::vector<int>>& points) noexcept
    {
        constexpr std::array fns{
            impl<1 << 12>,
            impl<1 << 15>,
            impl<1 << 18>,
        };
        const u32 n = static_cast<u32>(points.size());
        const u32 index =
            u32{n > (1u << 12) * 4 / 5} + u32{n > (1u << 15) * 4 / 5};
        const u32 groups = fns.data()[index](points);
        if (groups <= 2) return n + 1;
        if (groups == n) return 3;
        return count_activated(n);
    }
};
