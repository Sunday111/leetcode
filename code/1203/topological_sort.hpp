#pragma once

#include "integral_aliases.hpp"

template <typename Node, typename ForEachChild, typename InDegreeOf>
[[nodiscard, gnu::always_inline, gnu::flatten]] bool topological_sort(
    u32 num_nodes,
    ForEachChild&& for_each_child,
    InDegreeOf&& in_degree_of,
    Node* order,
    u32* in_degree)
{
    u32 count = 0;
    for (u32 node = 0; node != num_nodes; ++node)
    {
        const u32 degree = static_cast<u32>(in_degree_of(node));
        in_degree[node] = degree;
        if (degree == 0) order[count++] = static_cast<Node>(node);
    }

    for (u32 i = 0; i != count; ++i)
    {
        for_each_child(
            order[i],
            [&] [[gnu::always_inline]] (u32 child)
            {
                if (--in_degree[child] == 0)
                {
                    order[count++] = static_cast<Node>(child);
                }
            });
    }

    return count == num_nodes;
}
