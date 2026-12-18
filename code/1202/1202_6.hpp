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

struct LC_SOLUTION_NAME(_6)
{
    static constexpr u32 kMaxN = 100'000;
    static constexpr u32 kRoot = u32{1} << 31;
    inline static u32 link[kMaxN];     // NOLINT
    inline static u32 indices[kMaxN];  // NOLINT

    static u32 find(u32 x)
    {
        while (link[x] < kRoot)
        {
            u32 p = link[x];
            if (link[p] >= kRoot) return p;
            x = link[x] = link[p];
        }
        return x;
    }

    [[gnu::flatten, gnu::no_sanitize_address, gnu::target("bmi,bmi2")]]
    static std::string smallestStringWithSwaps(
        std::string& s,
        const std::vector<std::vector<int>>& pairs)
    {
        u32 m = static_cast<u32>(pairs.size());
        if (!m) return std::move(s);
        u32 n = static_cast<u32>(s.size());
        auto* rows = pairs.data();
        char* d = s.data();
        u32 words = (n + 63) / 64;
        u64 storage[(kMaxN + 63) / 64];
        __builtin_memset(storage, 0, words * sizeof(*storage));
        BitsetView<u64, kMaxN> seen{storage};

        // Fresh pairs are already in final order unless another edge joins
        // them.
        u32 components = n;
        bool larger = false;
        for (u32 k = 0; k != m; ++k)
        {
            auto p = rows[k].begin();
            u32 x = static_cast<u32>(*p++);
            u32 y = static_cast<u32>(*p);
            if (x == y) continue;
            bool has_x = bsv_get(seen, x), has_y = bsv_get(seen, y);
            if (!has_x) bsv_set<true>(seen, x);
            if (!has_y) bsv_set<true>(seen, y);
            if (!has_x && !has_y)
            {
                link[x] = 0u - 2;
                link[y] = x;
                swp(d[x], d[y], x < y ? d[x] > d[y] : d[y] > d[x]);
            }
            else if (has_x != has_y)
            {
                swp(x, y, has_y);
                u32 root = find(x);
                --link[root];
                link[y] = root;
                larger = true;
            }
            else
            {
                x = find(x);
                y = find(y);
                if (x == y) continue;
                swp(x, y, link[x] > link[y]);
                link[x] += link[y];
                link[y] = x;
                larger = true;
            }
            if (--components == 1) break;
        }
        if (!larger) return std::move(s);
        if (components == 1)
        {
            u32 freq[26]{};
            for (u32 i = 0; i != n; ++i) ++freq[(d[i] - 'a') & 31];
            for (u32 c = 0; c != 26; ++c)
            {
                __builtin_memset(d, static_cast<int>('a' + c), freq[c]);
                d += freq[c];
            }
            return std::move(s);
        }

        // Assign each larger component a bucket on its first visit, in index
        // order.
        u32 used = 0;
        for (u32 w = 0; w != words; ++w)
        {
            for (u64 bits = storage[w]; bits; bits = pop_lsb(bits))
            {
                u32 i = w * 64 + ctr_zero(bits);
                u32 root = find(i);
                u32& end = link[root];
                if (end == 0u - 2) continue;
                if (end >= 0u - kMaxN)
                {
                    u32 size = 0u - end;
                    end = kRoot + used;
                    used += size;
                }
                if (root != i) link[i] = root;
                indices[end++ - kRoot] = i;
            }
        }

        for (u32 begin = 0; begin != used;)
        {
            u32 first = indices[begin];
            u32 root = link[first] < kRoot ? link[first] : first;
            u32 end = link[root] - kRoot;
            if (end - begin <= 8)
            {
                for (u32 i = begin + 1; i != end; ++i)
                {
                    u32 j = i;
                    char ch = d[indices[i]];
                    while (j != begin && d[indices[j - 1]] > ch)
                    {
                        d[indices[j]] = d[indices[j - 1]];
                        --j;
                    }
                    d[indices[j]] = ch;
                }
            }
            else
            {
                u32 freq[26]{};
                for (u32 i = begin; i != end; ++i)
                {
                    ++freq[(d[indices[i]] - 'a') & 31];
                }
                u32 i = begin;
                for (u32 c = 0; c != 26; ++c)
                {
                    u32 stop = i + freq[c];
                    for (; i != stop; ++i)
                    {
                        d[indices[i]] = static_cast<char>('a' + c);
                    }
                }
            }
            begin = end;
        }
        return std::move(s);
    }
};
