#include <string>
#include <vector>

#include "bitsets/ctr_zero.hpp"
#include "bitsets/pop_lsb.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"
#include "swp.hpp"
#include "runtime/sync_stdio.hpp"  // IWYU pragma: keep

struct LC_SOLUTION_NAME(_5)
{
    static constexpr u32 kMaxN = 100'000;
    static constexpr u32 kLarge = 1u << 31;

    struct Histogram
    {
        u32 freq[26];
        u32 mask;
    };

    inline static u32 links[kMaxN];                // NOLINT
    inline static u32 group[kMaxN];                // NOLINT
    inline static u64 packed[kMaxN];               // NOLINT
    inline static u64 touched[(kMaxN + 63) / 64];  // NOLINT
    inline static Histogram hist[kMaxN / 9];       // NOLINT

    [[gnu::flatten, gnu::no_sanitize_address]]
    static std::string smallestStringWithSwaps(
        std::string& s,
        const std::vector<std::vector<int>>& pairs)
    {
        u32 m = static_cast<u32>(pairs.size());
        if (!m) return std::move(s);
        auto* rows = pairs.data();
        char* d = s.data();
        u32 n = static_cast<u32>(s.size());

        // Untouched vertices have link zero. A root holds its negated size,
        // and a child holds its parent's index plus one.
        auto root = [](u32 i)
        {
            while (links[i] <= kMaxN)
            {
                u32 p = links[i] - 1;
                u32 next = links[p];
                if (next > kMaxN) return p;
                links[i] = next;
                i = next - 1;
            }
            return i;
        };
        auto touch = [](u32 i)
        {
            touched[i >> 6] |= u64{1} << (i & 63);
            links[i] = ~u32{};
        };
        u32 merges = 0;
        bool only_pairs = true;
        for (u32 k = 0; k != m; ++k)
        {
            auto p = rows[k].begin();
            u32 i = static_cast<u32>(*p++);
            u32 j = static_cast<u32>(*p);
            if (i == j) continue;
            if (!links[i] && !links[j])
            {
                touch(i);
                touch(j);
                swp(i, j, i > j);
                swp(d[i], d[j], d[i] > d[j]);
                links[i] = 0u - 2;
                links[j] = i + 1;
                if (++merges + 1 == n) break;
                continue;
            }
            if (!links[i]) touch(i);
            if (!links[j]) touch(j);
            u32 a = root(i), b = root(j);
            if (a == b) continue;
            swp(a, b, links[a] > links[b]);
            links[a] += links[b];
            links[b] = a + 1;
            if (++merges + 1 == n) break;
            only_pairs = false;
        }
        if (!merges) return std::move(s);
        u32 words = (n + 63) / 64;
        if (merges + 1 == n)
        {
            __builtin_memset(links, 0, n * sizeof(*links));
            __builtin_memset(touched, 0, words * sizeof(*touched));
            u32 freq[26]{};
            for (u32 i = 0; i != n; ++i) ++freq[(d[i] - 'a') & 31];
            char* out = d;
            for (u32 c = 0; c != 26; ++c)
            {
                __builtin_memset(out, static_cast<int>('a' + c), freq[c]);
                out += freq[c];
            }
            return std::move(s);
        }
        if (only_pairs)
        {
            for (u32 w = 0; w != words; ++w)
            {
                for (u64 bits = touched[w]; bits; bits = pop_lsb(bits))
                {
                    links[w * 64 + ctr_zero(bits)] = 0;
                }
                touched[w] = 0;
            }
            return std::move(s);
        }

        // A small component fits in eight sorted bytes; larger components
        // receive consecutive histogram slots. Disjoint pairs are already
        // sorted.
        u32 allocated = 0;
        for (u32 w = 0; w != words; ++w)
        {
            for (u64 bits = touched[w]; bits; bits = pop_lsb(bits))
            {
                u32 i = w * 64 + ctr_zero(bits);
                u32 r = root(i);
                u32 tag = links[r];
                if (tag == 0u - 2)
                {
                    group[i] = 0;
                    continue;
                }
                if (i != r) links[i] = r + 1;
                if (tag >= 0u - 8)
                {
                    u64 v = static_cast<u64>('z' - d[i] + 1);
                    u64 x = packed[r];
                    constexpr u64 high = 0x8080808080808080;
                    constexpr u64 ones = 0x0101010101010101;
                    // Each high bit prevents a borrow from the next byte.
                    // Insert before the first smaller reversed letter code.
                    u64 less = ~((x | high) - v * ones) & high;
                    u64 pos = (less & -less) >> 7;
                    u64 tail = x & -pos;
                    packed[r] = (x ^ tail) | (tail << 8) | (v * pos);
                    group[i] = r + 1;
                }
                else
                {
                    if (tag > kLarge + kMaxN)
                    {
                        links[r] = tag = kLarge + allocated++;
                    }
                    Histogram& h = hist[tag - kLarge];
                    u32 c = (d[i] - 'a') & 31;
                    ++h.freq[c];
                    h.mask |= 1u << c;
                    group[i] = tag;
                }
            }
        }
        for (u32 w = 0; w != words; ++w)
        {
            for (u64 bits = touched[w]; bits; bits = pop_lsb(bits))
            {
                u32 i = w * 64 + ctr_zero(bits);
                links[i] = 0;
                u32 tag = group[i];
                if (!tag) continue;
                if (tag < kLarge)
                {
                    u64& x = packed[tag - 1];
                    d[i] = static_cast<char>('z' + 1 - (x & 255));
                    x >>= 8;
                }
                else
                {
                    Histogram& h = hist[tag - kLarge];
                    u32 c = ctr_zero(h.mask);
                    h.mask = pop_lsb(h.mask, !--h.freq[c]);
                    d[i] = static_cast<char>('a' + c);
                }
            }
            touched[w] = 0;
        }
        return std::move(s);
    }
};
