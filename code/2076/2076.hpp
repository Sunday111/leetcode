#include <vector>

#include "bitsets/bitset_view/bsv_fill.hpp"
#include "bitsets/bitset_view/bsv_inplace_or.hpp"
#include "bitsets/bitset_view/bsv_intersects.hpp"
#include "bitsets/bitset_view/bsv_set.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"
#include "swap_if.hpp"

class LC_SOLUTION_NAME()
{
    static constexpr u32 kMaxN = 1000;
    static constexpr u32 kMaxRequests = 1000;
    static constexpr u32 word_bits = 64;
    static constexpr u32 max_words = (kMaxN + word_bits - 1) / word_bits;

    struct Node
    {
        u16 parent;
        u16 size;
    };

    inline static u64 storage[kMaxN * 2 * max_words];
    inline static Node nodes[kMaxN];
    inline static bool accepted[kMaxRequests];

    static u32 find(u32 x) noexcept
    {
        while (nodes[x].parent != x)
        {
            auto& parent = nodes[x].parent;
            x = parent = nodes[parent].parent;
        }
        return x;
    }

    template <u32 words>
    [[gnu::target("avx2"), gnu::flatten, gnu::no_sanitize_address]]
    static std::vector<bool> process(
        u32 n,
        const std::vector<std::vector<int>>& restrictions,
        const std::vector<std::vector<int>>& requests) noexcept
    {
        using Bits = BitsetView<u64, words * word_bits>;
        const auto allies = [] [[gnu::always_inline]] (u32 i)
        {
            return Bits{storage + 2 * words * i};
        };
        const auto foes = [] [[gnu::always_inline]] (u32 i)
        {
            return Bits{storage + 2 * words * i + words};
        };
        const auto reset = [&](u32 i)
        {
            nodes[i] = {.parent = static_cast<u16>(i), .size = 1};
            bsv_fill<false>(allies(i));
            bsv_fill<false>(foes(i));
            bsv_set<true>(allies(i), i);
        };
        // Only request endpoints can become members of a merged group.
        if (2 * requests.size() < n)
        {
            for (const auto& request : requests)
            {
                reset(request[0] & 1023);
                reset(request[1] & 1023);
            }
        }
        else
        {
            for (u32 i = 0; i != n; ++i) reset(i);
        }
        for (const auto& restriction : restrictions)
        {
            const u32 i = restriction[0] & 1023, j = restriction[1] & 1023;
            bsv_set<true>(foes(i), j);
            bsv_set<true>(foes(j), i);
        }

        bool* output = accepted;
        for (const auto& request : requests)
        {
            u32 i = find(request[0] & 1023);
            u32 j = find(request[1] & 1023);
            if (i == j)
            {
                *output++ = true;
                continue;
            }

            const bool conflict = bsv_intersects(foes(i), allies(j));
            *output++ = !conflict;
            if (conflict) continue;

            swap_if(nodes[i].size < nodes[j].size, i, j);
            nodes[j].parent = i & 0xffff;
            nodes[i].size += nodes[j].size;
            bsv_inplace_or(allies(i), allies(j));
            bsv_inplace_or(foes(i), foes(j));
        }
        return std::vector<bool>(accepted, output);
    }

public:
    [[gnu::target("avx2"), gnu::flatten, gnu::no_sanitize_address]]
    static std::vector<bool> friendRequests(
        u32 n,
        const std::vector<std::vector<int>>& restrictions,
        const std::vector<std::vector<int>>& requests) noexcept
    {
        if (restrictions.empty())
        {
            return std::vector<bool>(requests.size(), true);
        }
        if (n <= 64) return process<1>(n, restrictions, requests);
        if (n <= 128) return process<2>(n, restrictions, requests);
        if (n <= 256) return process<4>(n, restrictions, requests);
        if (n <= 512) return process<8>(n, restrictions, requests);
        return process<16>(n, restrictions, requests);
    }
};
