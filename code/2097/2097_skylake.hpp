#include <cstddef>
#include <cstring>
#include <new>
#include <utility>
#include <vector>

#include "2097_hash_map.hpp"
#include "bitsets/ctl_zero.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"
#include "runtime/sync_stdio.hpp"

class LC_SOLUTION_NAME(_skylake)
{
    static constexpr u32 kMaxEdges = 100'000;

    // Edge 0 ends a list. Traversal drains every head back to zero.
    inline static u32 head[kMaxEdges + 1];
    inline static u8 balance[kMaxEdges + 1];

    static constexpr u32 kLargeCapacity = 163'840;
    template <typename Index, u32 max_edges, u32 slots>
    struct Workspace
    {
        using Id = Index;
        struct Edge
        {
            Id to, next;
        };
        Edge links[max_edges + 1];
        Id table[slots];
    };
    using Small = Workspace<u16, 65'534, 1 << 17>;
    using Large = Workspace<u32, kMaxEdges, kLargeCapacity>;
    alignas(Large) inline static std::byte storage[sizeof(Large)];
    static_assert(sizeof(Small) <= sizeof(Large));
    inline static u32 labels[kMaxEdges + 1];

    // Force the row access itself inline across the ASan boundary.
    [[gnu::always_inline]] static auto* data(auto& v) noexcept
    {
        [[clang::always_inline]] return &*v.begin();
    }

    template <typename Work, u32 capacity = 0>
    [[gnu::target("arch=skylake"),
      gnu::always_inline,
      gnu::no_sanitize_address]]
    static std::vector<std::vector<int>> solve(
        std::vector<std::vector<int>>& input,
        u32 n) noexcept
    {
        auto& pairs = reinterpret_cast<std::vector<std::vector<u32>>&>(input);
        const u32 max_nodes = n + 1;
        using Id = typename Work::Id;
        auto& work = *::new (storage) Work;
        auto* links = work.links;
        auto* slots = work.table;
        HashMap<Id, capacity> index(
            slots,
            labels,
            capacity ? capacity : (1u << (32 - ctl_zero(2 * max_nodes - 1))));
        std::memset(balance, 0, max_nodes);
        u32 edge = 0;
        auto* const begin = data(pairs);
        auto* const end = begin + n;
        for (auto* row = begin; row != end; ++row)
        {
            auto* pair = data(*row);
            const u32 from = index.get_or_add(pair[0]);
            const u32 to = index.get_or_add(pair[1]);
            links[++edge] = {static_cast<Id>(to), static_cast<Id>(head[from])};
            head[from] = edge;
            ++balance[from];
            --balance[to];
        }

        // Only the open trail's start has final balance 1 modulo 256.
        auto* start =
            static_cast<const u8*>(std::memchr(balance, 1, index.size()));
        u32 root = start ? static_cast<u32>(start - balance) : 0;
        // The hash slots are free once every label has an index.
        Id* q = slots;
        u32 qs = 0;
        q[qs++] = static_cast<Id>(root);
        auto* out = end;
        while (qs)
        {
            const u32 v = q[qs - 1];
            if (u32 e = head[v])
            {
                head[v] = links[e].next;
                q[qs++] = static_cast<Id>(links[e].to);
                continue;
            }
            // Backtracking produces the trail in reverse.
            if (--qs)
            {
                auto* pair = data(*--out);
                pair[0] = index.key(q[qs - 1]);
                pair[1] = index.key(v);
            }
        }
        return std::move(input);
    }

public:
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static std::vector<std::vector<int>> validArrangement(
        std::vector<std::vector<int>>& input) noexcept
    {
        const auto n = static_cast<u32>(input.size());
        // Slots hold one-based IDs for up to n + 1 distinct labels.
        if (n <= 65'534) return solve<Small>(input, n);
        return solve<Large, kLargeCapacity>(input, n);
    }
};
