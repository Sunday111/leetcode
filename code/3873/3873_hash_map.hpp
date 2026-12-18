#include <algorithm>
#include <bit>
#include <vector>

#include "integral_aliases.hpp"
#include "solution_name.hpp"
#include "swap_if_greater.hpp"
#include "runtime/sync_stdio.hpp"
#include "union_find.hpp"

struct HashMap
{
    struct Entry
    {
        int key;
        u32 id_plus_one;
    };

    inline static Entry slots[std::bit_ceil(2u * 100'001)];
    u32 mask;

    explicit HashMap(u32 count) noexcept : mask(std::bit_ceil(2 * count) - 1)
    {
        std::fill_n(slots, mask + 1, Entry{});
    }

    u32 get_or_add(int key, u32 id) const noexcept
    {
        u32 i =
            ((u64{static_cast<u32>(key)} * 0x9e3779b97f4a7c15ULL) >> 32) & mask;
        while (slots[i].id_plus_one && slots[i].key != key) i = (i + 1) & mask;
        auto& slot = slots[i];
        if (!slot.id_plus_one) slot = {key, id + 1};
        return slot.id_plus_one - 1;
    }
};

struct LC_SOLUTION_NAME(_hash_map)
{
    using UF = UnionFind<u32>;
    using Node = typename UF::Node;
    inline static Node nodes[100'001];
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 maxActivated(std::vector<std::vector<int>>& points) noexcept
    {
        const u32 n = static_cast<u32>(points.size());
        UF uf{nodes, n};
        u32 g = n;
        for (u32 axis = 0; axis != 2 && g > 2; ++axis)
        {
            HashMap map(n);
            for (u32 id = 0; id != n && g > 2; ++id)
            {
                u32 first = map.get_or_add(points[id][axis], id);
                if (first != id) g -= uf.merge(id, first);
            }
        }
        if (g <= 2) return n + 1;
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
};
