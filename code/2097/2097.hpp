#include <algorithm>
#include <utility>
#include <vector>

#include "2097_hash_map.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"

class LC_SOLUTION_NAME()
{
    static constexpr u32 kMaxEdges = 100'000;

    inline static u32 links[kMaxEdges];

    struct Edge
    {
        u32 from, to;
    };
    inline static Edge edges[kMaxEdges];

    struct Node
    {
        u32 offset, degree, in_degree;
    };

    inline static Node nodes[kMaxEdges + 1];

public:
    static std::vector<std::vector<int>> validArrangement(
        std::vector<std::vector<int>>& input)
    {
        auto& pairs = reinterpret_cast<std::vector<std::vector<u32>>&>(input);
        const u32 max_nodes = static_cast<u32>(pairs.size()) + 1;
        auto index = make_hash_map<kMaxEdges + 1>(max_nodes);
        std::fill_n(nodes, max_nodes, Node{});
        auto* end = edges;
        for (const auto& pair : pairs)
        {
            const u32 from = index.get_or_add(pair.data()[0]),
                      to = index.get_or_add(pair.data()[1]);
            *end++ = {from, to};
            ++nodes[from].degree;
            ++nodes[to].in_degree;
        }

        u32 root = edges[0].from, offset = 0;
        for (u32 id = 0; id != index.size(); ++id)
        {
            auto& node = nodes[id];
            if (node.degree > node.in_degree) root = id;
            node.offset = offset;
            offset += node.degree;
            node.degree = 0;
        }

        for (auto* edge = edges; edge != end; ++edge)
        {
            auto& node = nodes[edge->from];
            links[node.offset + node.degree++] = edge->to;
        }

        u32 q[kMaxEdges + 1], qs = 0;
        q[qs++] = root;
        auto out = pairs.rbegin();
        while (qs)
        {
            const u32 v = q[qs - 1];
            auto& node = nodes[v];
            if (node.degree)
            {
                q[qs++] = links[node.offset + --node.degree];
                continue;
            }

            if (--qs)
            {
                auto* pair = (out++)->data();
                pair[0] = index.key(q[qs - 1]);
                pair[1] = index.key(v);
            }
        }
        return std::move(input);
    }
};
