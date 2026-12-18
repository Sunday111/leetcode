#include <string>
#include <vector>

#include "bitsets/bitset_view/bsv_get.hpp"
#include "bitsets/bitset_view/bsv_set.hpp"
#include "bitsets/ctr_zero.hpp"
#include "bitsets/pop_lsb.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"
#include "swp.hpp"
#include "runtime/sync_stdio.hpp"  // IWYU pragma: keep

struct LC_SOLUTION_NAME(_2)
{
    struct Counts
    {
        u32 freq[26];
        u32 m;

        void add(char ch)
        {
            u32 ci = (ch - 'a') & 31;
            ++freq[ci];
            m |= 1u << ci;
        }

        char pop_smallest()
        {
            u32 ci = ctr_zero(m);
            m = pop_lsb(m, !--freq[ci]);
            return static_cast<char>(ci + 'a');
        }
    };

    static constexpr u32 kMaxN = 100'000;
    inline static u32 parent[kMaxN];     // NOLINT
    inline static u8 rank[kMaxN];        // NOLINT
    inline static Counts counts[kMaxN];  // NOLINT

    [[gnu::flatten, gnu::no_sanitize_address, gnu::target("bmi2")]]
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

        static u32 active[kMaxN / 8];  // At most two endpoints per pair.
        u32 active_count = 0;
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
            // Overlapping pairs still need union-find. Only their endpoints can
            // move.
            if (m <= n / 16)
            {
                for (u32 k = 0; k != m; ++k)
                {
                    auto p = rows[k].begin();
                    bsv_set<true>(seen, static_cast<u32>(*p++));
                    bsv_set<true>(seen, static_cast<u32>(*p));
                }
                for (u32 w = 0; w != words; ++w)
                {
                    for (u64 mask = storage[w]; mask; mask = pop_lsb(mask))
                    {
                        active[active_count++] = w * 64 + ctr_zero(mask);
                    }
                }
            }
        }

        if (active_count)
        {
            for (u32 k = 0; k != active_count; ++k)
            {
                u32 i = active[k];
                parent[i] = i;
                rank[i] = 0;
            }
        }
        else
        {
            __builtin_memset(rank, 0, n);
            for (u32 x = 0; x != n; ++x) parent[x] = x;
        }

        auto find = [] [[gnu::always_inline]] (u32 x)
        {
            // Path halving
            while (parent[x] != x)
            {
                u32& p = parent[x];
                x = p = parent[p];
            }
            return x;
        };

        auto merge = [&find](u32 x, u32 y)
        {
            // Union by rank
            x = find(x);
            y = find(y);

            if (x != y)
            {
                swp(x, y, rank[x] < rank[y]);
                parent[y] = x;
                rank[x] += rank[x] == rank[y];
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

        for (u32 k = 0; k != (active_count ? active_count : n); ++k)
        {
            u32 i = active_count ? active[k] : k;
            u32 id = find(i);
            if (!rank[id]) continue;
            parent[i] = id;
            counts[id].add(d[i]);
        }

        for (u32 k = 0; k != (active_count ? active_count : n); ++k)
        {
            u32 i = active_count ? active[k] : k;
            u32 id = parent[i];
            if (!rank[id]) continue;
            d[i] = counts[id].pop_smallest();
        }

        return std::move(s);
    }
};
