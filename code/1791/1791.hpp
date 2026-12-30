#include <vector>

#include "bitsets/bitset_view/bitset_view.hpp"
#include "bitsets/bitset_view/bsv_fill.hpp"
#include "bitsets/bitset_view/bsv_required_buffer_words.hpp"
#include "bitsets/bitset_view/bsv_set.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME()
{
    inline static constexpr u64 kMaxN = 100'000;
    inline static constexpr u64 kCapacity = 2 * kMaxN;
    inline static u64 words[bsv_required_buffer_words<u64>(kCapacity)];
    inline static constexpr BitsetView<u64, kCapacity> bsv{words};

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 findCenter(const std::vector<std::vector<int>>& edges) noexcept
    {
        bsv_fill<false>(BitsetView{words, 2 * (edges.size() + 1u)});

        auto visit = [&] [[gnu::always_inline]] (u32 i) -> u32
        {
            auto lo = bsv_set<true>(bsv, 2 * i).changed;
            auto hi = bsv_set<true>(bsv, 2 * i + 1, !lo).changed;
            return i & -u32{!(lo | hi)};
        };

        for (auto& e : edges)
        {
            u32 i = static_cast<u32>(e[0]);
            u32 j = static_cast<u32>(e[1]);
            u32 t = visit(i) | visit(j);
            if (t) return t;
        }

        return 0;
    }
};
