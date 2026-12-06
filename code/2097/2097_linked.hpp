#include <algorithm>
#include <cstring>
#include <utility>
#include <vector>

#include "2097_hash_map.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"

class LC_SOLUTION_NAME(_linked)
{
    static constexpr u32 kMaxEdges = 100'000;

    struct Edge
    {
        u32 to, next;
    };
    inline static Edge links[kMaxEdges + 1];
    // Edge 0 ends a list. Traversal drains every head back to zero.
    inline static u32 head[kMaxEdges + 1];
    inline static u8 balance[kMaxEdges + 1];

public:
    [[gnu::flatten, gnu::no_sanitize_address]]
    static std::vector<std::vector<int>> validArrangement(
        std::vector<std::vector<int>>& input)
    {
        auto& pairs = reinterpret_cast<std::vector<std::vector<u32>>&>(input);
        const u32 max_nodes = static_cast<u32>(pairs.size()) + 1;
        auto index = make_hash_map<kMaxEdges + 1>(max_nodes);
        std::fill_n(balance, max_nodes, u8{});
        u32 edge = 0;
        auto* const begin = pairs.data();
        auto* const end = begin + pairs.size();
        for (auto* row = begin; row != end; ++row)
        {
            auto* pair = row->data();
            const u32 from = index.get_or_add(pair[0]);
            const u32 to = index.get_or_add(pair[1]);
            links[++edge] = {to, head[from]};
            head[from] = edge;
            ++balance[from];
            --balance[to];
        }

        // Only the open trail's start has final balance 1 modulo 256.
        auto* start =
            static_cast<const u8*>(std::memchr(balance, 1, index.size()));
        u32 root = start ? static_cast<u32>(start - balance) : 0;
        u32 q[kMaxEdges + 1], qs = 0;
        q[qs++] = root;
        auto* out = end;
        while (qs)
        {
            const u32 v = q[qs - 1];
            if (u32 e = head[v])
            {
                head[v] = links[e].next;
                q[qs++] = links[e].to;
                continue;
            }
            // Backtracking produces the trail in reverse.
            if (--qs)
            {
                auto* pair = (--out)->data();
                pair[0] = index.key(q[qs - 1]);
                pair[1] = index.key(v);
            }
        }
        return std::move(input);
    }
};
