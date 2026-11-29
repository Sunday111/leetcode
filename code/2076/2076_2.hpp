#include <vector>

#include "bitsets/bitset_view/bsv_fill.hpp"
#include "bitsets/bitset_view/bsv_inplace_or.hpp"
#include "bitsets/bitset_view/bsv_intersects.hpp"
#include "bitsets/bitset_view/bsv_set.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"
#include "swap_if.hpp"
#include "union_find.hpp"

class LC_SOLUTION_NAME(_2)
{
    static constexpr u32 kMaxN = 1000;
    static constexpr u32 kMaxRequests = 1000;
    inline static UnionFind<u16>::Node nodes[kMaxN];
    inline static u64 storage[2 * kMaxN * ((kMaxN + 63) / 64)];
    inline static bool accepted[kMaxRequests];

    template <u32 words>
    [[gnu::flatten]]
    static auto run(u32 n, const auto& bans, const auto& requests) noexcept
    {
        using Bits = BitsetView<u64, words * 64>;
        const auto allies = [](u32 i)
        {
            return Bits{storage + 2 * words * i};
        };
        const auto foes = [](u32 i)
        {
            return Bits{storage + (2 * i + 1) * words};
        };
        UnionFind<u16> sets(nodes, 0);
        const auto endpoints = requests.size() * 2;
        // Only request endpoints need fresh rows when there are few requests.
        for (u32 k = 0; k < n && k < endpoints; ++k)
        {
            const u32 i = endpoints < n ? requests[k / 2][k % 2] & 1023 : k;
            nodes[i] = {.size = 1, .parent = static_cast<u16>(i)};
            bsv_fill<false>(BitsetView<u64, 2 * words * 64>{allies(i).words});
            bsv_set<true>(allies(i), i);
        }
        for (const auto& ban : bans)
        {
            const u32 a = ban[0] & 1023, b = ban[1] & 1023;
            bsv_set<true>(foes(a), b);
            bsv_set<true>(foes(b), a);
        }
        bool* out = accepted;
        for (const auto& request : requests)
        {
            u16 a = sets.find(request[0] & 1023);
            u16 b = sets.find(request[1] & 1023);
            const bool allow = a == b || !bsv_intersects(foes(a), allies(b));
            *out++ = allow;
            if (!allow || a == b) continue;
            swap_if(nodes[a].size < nodes[b].size, a, b);
            nodes[b].parent = a;
            nodes[a].size += nodes[b].size;
            bsv_inplace_or(allies(a), allies(b));
            bsv_inplace_or(foes(a), foes(b));
        }
        return std::vector<bool>(accepted, out);
    }

public:
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static std::vector<bool>
    friendRequests(u32 n, const auto& bans, const auto& requests) noexcept
    {
        if (bans.empty()) return std::vector<bool>(requests.size(), true);
        if (n <= 256) return run<4>(n, bans, requests);
        if (n <= 512) return run<8>(n, bans, requests);
        return run<16>(n, bans, requests);
    }
};
