#include <array>
#include <bit>
#include <vector>

#include "bitsets/bitset_view/bsv_fill.hpp"
#include "bitsets/bitset_view/bsv_get.hpp"
#include "bitsets/bitset_view/bsv_set.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"
#include "swap_if_greater.hpp"
#include "union_find.hpp"

namespace fixed_hash_map
{
struct Entry
{
    int key;
    u32 id;
};

struct Storage
{
    static constexpr u32 kCapacity = std::bit_ceil(2u * 100'001);
    inline static Entry slots[kCapacity];
    inline static u64 bits[kCapacity / 64];
};

template <u32 capacity>
struct HashMap : private Storage
{
    static constexpr u32 mask = capacity - 1;

    BitsetView<u64, capacity> used{bits};

    HashMap() noexcept { bsv_fill<false>(used); }

    u32 get_or_add(int key, u32 id) const noexcept
    {
        u32 i =
            ((u64{static_cast<u32>(key)} * 0x9e3779b97f4a7c15ULL) >> 32) & mask;
        while (bsv_get(used, i))
        {
            if (slots[i].key == key) return slots[i].id;
            i = (i + 1) & mask;
        }
        bsv_set<true>(used, i);
        slots[i] = {key, id};
        return id;
    }
};

}  // namespace fixed_hash_map

struct LC_SOLUTION_NAME(_fixed_hash_map)
{
    using UF = UnionFind<u32>;
    using Node = typename UF::Node;
    inline static Node nodes[100'001];
    template <u32 capacity>
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 impl(std::vector<std::vector<int>>& points) noexcept
    {
        const u32 n = static_cast<u32>(points.size());
        UF uf{nodes, n};
        u32 g = n;
        for (u32 axis = 0; axis != 2 && g > 2; ++axis)
        {
            fixed_hash_map::HashMap<capacity> map;
            for (u32 id = 0; id != n && g > 2; ++id)
            {
                u32 first = map.get_or_add(points[id][axis], id);
                if (first != id) g -= uf.merge(id, first);
            }
        }
        return g;
    }

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 count_activated(u32 n) noexcept
    {
        u32 two_biggest[2]{0, 0};
        for (u32 id = 0; id != n; ++id)
        {
            auto& x = nodes[id];
            if (x.parent == id)
            {
                u32 sz = x.size;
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
        if (fns[index](points) <= 2)
        {
            return n + 1;
        }
        return count_activated(n);
    }
};
