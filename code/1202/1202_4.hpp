#include <algorithm>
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

struct LC_SOLUTION_NAME(_4)
{
    static constexpr u32 kMaxN = 100'000;
    inline static u32 parent[kMaxN];     // NOLINT
    inline static u32 next[kMaxN];       // NOLINT
    inline static u32 roots[kMaxN / 2];  // NOLINT

    [[gnu::flatten, gnu::no_sanitize_address, gnu::target("avx2")]]
    static std::string smallestStringWithSwaps(
        std::string& s,
        const std::vector<std::vector<int>>& pairs)
    {
        u32 m = static_cast<u32>(pairs.size());
        if (!m) return std::move(s);
        u32 n = static_cast<u32>(s.size());
        auto* rows = pairs.data();
        char* chars = s.data();

        u64 storage[(kMaxN + 63) / 64];
        u32 words = (n + 63) / 64;
        BitsetView<u64, kMaxN> seen{storage};
        bool sparse = false;
        if (m <= n / 2)
        {
            __builtin_memset(storage, 0, words * sizeof(*storage));
            sparse = m <= n / 16;
            bool disjoint = true;
            for (u32 k = 0; k != m; ++k)
            {
                auto p = rows[k].begin();
                u32 a = static_cast<u32>(*p++);
                u32 b = static_cast<u32>(*p);
                if (a == b) continue;
                if (bsv_get(seen, a) || bsv_get(seen, b))
                {
                    disjoint = false;
                    if (!sparse) break;
                }
                bsv_set<true>(seen, a);
                bsv_set<true>(seen, b);
                if (disjoint)
                {
                    swp(a, b, a > b);
                    swp(chars[a], chars[b], chars[a] > chars[b]);
                }
            }
            if (disjoint) return std::move(s);
        }

        auto visit = [&](auto operation)
        {
            if (sparse)
            {
                for (u32 w = 0; w != words; ++w)
                {
                    for (u64 bits = storage[w]; bits; bits = pop_lsb(bits))
                    {
                        operation(w * 64 + ctr_zero(bits));
                    }
                }
            }
            else
            {
                for (u32 i = 0; i != n; ++i) operation(i);
            }
        };
        visit([] [[gnu::always_inline]] (u32 i) { parent[i] = i; });

        // Splice the higher of two parent links onto the lower path.
        u32 merges = 0;
        // Each edge can remove at most one component. Check connectivity
        // between batches so the common union loop needs no extra branch.
        for (u32 k = 0; k != m && merges + 1 != n;)
        {
            u32 end = k + std::min(m - k, std::max(32u, n - merges - 1));
            for (; k != end; ++k)
            {
                auto p = rows[k].begin();
                u32 a = static_cast<u32>(*p++);
                u32 b = static_cast<u32>(*p);
                if (a == b) continue;
                u32 pa = parent[a], pb = parent[b];
                while (pa != pb)
                {
                    if (pa > pb)
                    {
                        parent[a] = pb;
                        if (a == pa)
                        {
                            ++merges;
                            break;
                        }
                        a = pa;
                        pa = parent[a];
                    }
                    else
                    {
                        parent[b] = pa;
                        if (b == pb)
                        {
                            ++merges;
                            break;
                        }
                        b = pb;
                        pb = parent[b];
                    }
                }
            }
        }
        if (!merges) return std::move(s);
        if (merges == n - 1)
        {
            u32 freq[26]{};
            for (u32 i = 0; i != n; ++i) ++freq[(chars[i] - 'a') & 31];
            char* out = chars;
            for (u32 c = 0; c != 26; ++c)
            {
                __builtin_memset(out, 'a' + static_cast<int>(c), freq[c]);
                out += freq[c];
            }
            return std::move(s);
        }

        // Each smaller parent already points to its root. Prepend positions
        // as they arrive to obtain a descending list for each component.
        u32 groups = 0;
        visit(
            [&] [[gnu::always_inline]] (u32 i)
            {
                u32 root = parent[i] = parent[parent[i]];
                if (i == root)
                {
                    next[i] = i;
                    return;
                }
                if (next[root] == root) roots[groups++] = root;
                next[i] = next[root];
                next[root] = i;
            });
        for (u32 k = 0; k != groups; ++k)
        {
            u32 root = roots[k], last = next[root];
            if (next[last] == root)
            {
                swp(chars[root], chars[last], chars[root] > chars[last]);
                continue;
            }
            u32 freq[26]{};
            u32 mask = 0;
            u32 i = root;
            do
            {
                u32 c = static_cast<u32>('z' - chars[i]);
                ++freq[c];
                mask |= 1u << c;
                i = next[i];
            } while (i != root);
            i = last;
            do
            {
                u32 c = ctr_zero(mask);
                for (u32 count = freq[c]; count; --count)
                {
                    chars[i] = static_cast<char>('z' - c);
                    i = next[i];
                }
                mask = pop_lsb(mask);
            } while (mask);
        }
        return std::move(s);
    }
};
