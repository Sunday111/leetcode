#include <string>
#include <vector>

#include "bitsets/bitset_view/bsv_get.hpp"
#include "bitsets/bitset_view/bsv_set.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"
#include "swp.hpp"
#include "runtime/sync_stdio.hpp"  // IWYU pragma: keep

struct LC_SOLUTION_NAME(_3)
{
    struct Node
    {
        u32 size;
        u32 parent;
    };

    static constexpr u32 kMaxN = 100'000;
    inline static Node nodes[kMaxN];   // NOLINT
    inline static u32 indices[kMaxN];  // NOLINT

    [[gnu::flatten, gnu::no_sanitize_address, gnu::target("avx")]]
    static std::string smallestStringWithSwaps(
        std::string& s,
        const std::vector<std::vector<int>>& pairs)
    {
        u32 m = static_cast<u32>(pairs.size());
        auto* rows = pairs.data();
        if (!m)
        {
            return std::move(s);
        }

        u32 n = static_cast<u32>(s.size());
        char* d = s.data();

        // Order disjoint pairs directly. Earlier swaps remain valid on overlap.
        if (m <= n / 2)
        {
            u64 storage[(kMaxN + 63) / 64];
            u32 words = (n + 63) / 64;
            __builtin_memset(storage, 0, words * sizeof(*storage));
            BitsetView<u64, kMaxN> seen{storage};
            bool disjoint = true;
            for (u32 k = 0; k != m; ++k)
            {
                auto p = rows[k].begin();
                u32 i = static_cast<u32>(*p++);
                u32 j = static_cast<u32>(*p);
                if (i == j) continue;
                if (bsv_get(seen, i) || bsv_get(seen, j))
                {
                    disjoint = false;
                    break;
                }
                bsv_set<true>(seen, i);
                bsv_set<true>(seen, j);
                swp(i, j, i > j);
                swp(d[i], d[j], d[i] > d[j]);
            }
            if (disjoint) return std::move(s);
        }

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

        for (u32 k = 0; k != m; ++k)
        {
            auto p = rows[k].begin();
            u32 i = static_cast<u32>(*p++);
            u32 j = static_cast<u32>(*p);
            ng -= merge(i, j);
        }

        if (ng == n) return std::move(s);
        // A single component can be written one whole run per letter.
        if (ng == 1)
        {
            u32 freq[26]{};
            for (u32 i = 0; i != n; ++i) ++freq[(d[i] - 'a') & 31];
            char* out = d;
            for (u32 c = 0; c != 26; ++c)
            {
                __builtin_memset(out, 'a' + static_cast<int>(c), freq[c]);
                out += freq[c];
            }
            return std::move(s);
        }

        // Reuse root sizes as write cursors for the non-singleton buckets.
        u32 used = 0;
        for (u32 i = 0; i != n; ++i)
        {
            if (nodes[i].parent != i) continue;
            u32 size = nodes[i].size;
            nodes[i].size = size > 1 ? used : kMaxN;
            if (size > 1) used += size;
        }
        for (u32 i = 0; i != n; ++i)
        {
            u32 root = find(i);
            nodes[i].parent = root;
            u32& end = nodes[root].size;
            if (end != kMaxN) indices[end++] = i;
        }
        // Indices within each bucket are already in increasing order.
        for (u32 begin = 0; begin != used;)
        {
            u32 end = nodes[nodes[indices[begin]].parent].size;
            if (end - begin <= 8)
            {
                for (u32 j = begin + 1; j != end; ++j)
                {
                    char ch = d[indices[j]];
                    u32 k = j;
                    while (k != begin && ch < d[indices[k - 1]])
                    {
                        d[indices[k]] = d[indices[k - 1]];
                        --k;
                    }
                    d[indices[k]] = ch;
                }
            }
            else
            {
                u32 freq[26]{};
                for (u32 k = begin; k != end; ++k)
                {
                    ++freq[(d[indices[k]] - 'a') & 31];
                }
                u32 pos = begin;
                for (u32 c = 0; c != 26; ++c)
                {
                    u32 stop = pos + freq[c];
                    for (; pos != stop; ++pos)
                    {
                        d[indices[pos]] = static_cast<char>('a' + c);
                    }
                }
            }
            begin = end;
        }
        return std::move(s);
    }
};
