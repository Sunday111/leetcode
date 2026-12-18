#include <string>
#include <vector>

#include "bitsets/ctr_zero.hpp"
#include "bitsets/pop_lsb.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"
#include "swp.hpp"
#include "runtime/sync_stdio.hpp"  // IWYU pragma: keep

struct LC_SOLUTION_NAME()
{
    struct Node
    {
        u32 size;
        u32 parent;
    };

    struct Counts
    {
        u32 freq[26];
        u32 m;

        void add(char ch) noexcept
        {
            const u32 ci = (ch - 'a') & 31;
            [[assume(ci < 26)]];
            ++freq[ci];
            m |= 1u << ci;
        }

        char pop_smallest() noexcept
        {
            const u32 ci = ctr_zero(m);
            [[assume(ci < 26)]];
            m = pop_lsb(m, !--freq[ci]);
            return static_cast<char>(ci + 'a');
        }
    };

    static constexpr u32 kMaxN = 100001;
    inline static Node nodes[kMaxN];     // NOLINT
    inline static Counts counts[kMaxN];  // NOLINT

    [[gnu::flatten]] [[gnu::no_sanitize_address]] [[gnu::target(
        "arch=skylake")]]
    static std::string smallestStringWithSwaps(
        std::string& s,
        const std::vector<std::vector<int>>& pairs) noexcept
    {
        if (pairs.empty())
        {
            return std::move(s);
        }

        const u32 n = s.size() & ~u32{};
        char* d = s.data();

        [[assume(n <= kMaxN)]];

        for (u32 x = 0; x != n; ++x)
        {
            nodes[x] = {.size = 1, .parent = x};
        }

        auto find = [] [[gnu::always_inline]] (u32 x)
        {
            // Path halving
            while (nodes[x].parent != x)
            {
                u32& p = nodes[x].parent;
                x = p = nodes[p].parent;
            }
            return x;
        };

        auto merge = [&find](u32 x, u32 y)
        {
            // Union by size
            x = find(x);
            y = find(y);

            if (x != y)
            {
                swp(x, y, nodes[x].size < nodes[y].size);
                nodes[y].parent = x;
                nodes[x].size += nodes[y].size;
            }

            return x != y;
        };

        u32 ng = n;

        for (auto& p : pairs)
        {
            u32 i = static_cast<u32>(p[0]), j = static_cast<u32>(p[1]);
            ng -= merge(i, j);
        }

        // Special case: just one group
        // Counting sort on the full string
        if (ng == 1)
        {
            Counts x{};
            for (u32 i = 0; i != n; ++i) x.add(d[i]);
            for (u32 i = 0; i != n; ++i) d[i] = x.pop_smallest();

            return std::move(s);
        }

        for (u32 i = 0; i != n; ++i)
        {
            u32 id = find(i);
            if (nodes[id].size == 1) continue;
            nodes[i].parent = id;
            counts[id].add(d[i]);
        }

        for (u32 i = 0; i != n; ++i)
        {
            u32 id = nodes[i].parent;
            if (nodes[id].size == 1) continue;
            d[i] = counts[id].pop_smallest();
        }

        return std::move(s);
    }
};
