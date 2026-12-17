#include <memory_resource>
#include <unordered_map>
#include <vector>

#include "integral_aliases.hpp"
#include "solution_name.hpp"
#include "swap_if_greater.hpp"
#include "union_find.hpp"

struct LC_SOLUTION_NAME()
{
    using UF = UnionFind<u32>;
    using Node = typename UF::Node;
    inline static std::pmr::unsynchronized_pool_resource pool;
    inline static Node nodes[100'001];
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 maxActivated(std::vector<std::vector<int>>& points) noexcept
    {
        const u32 n = static_cast<u32>(points.size());
        UF uf{nodes, n};

        for (u32 t = 0; t != 2; ++t)
        {
            std::pmr::unordered_map<int, u32> m(&pool);
            m.reserve(n);

            for (u32 id = 0; id != n; ++id)
            {
                auto& p = points[id];
                auto [it, fresh] = m.try_emplace(p[t], id);
                if (!fresh) uf.merge(id, it->second);
            }
        }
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
