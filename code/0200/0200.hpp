#include <vector>

#include "bitsets/bitset_view/bsv_fill.hpp"
#include "bitsets/bitset_view/bsv_required_buffer_words.hpp"
#include "bitsets/bitset_view/bsv_set.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"
#include "union_find.hpp"

class LC_SOLUTION_NAME()
{
public:
    using UF = UnionFind<u32>;
    using Node = typename UF::Node;
    static constexpr u32 kMaxSide = 300;
    inline static Node nodes[kMaxSide * kMaxSide];
    inline static u64 words[bsv_required_buffer_words<u64>(kMaxSide)];
    [[gnu::flatten, gnu::no_sanitize_address, gnu::target("arch=skylake")]]
    static u32 numIslands(const std::vector<std::vector<char>>& g) noexcept
    {
        const u32 h = g.size() & ~u32{}, w = g[0].size() & ~u32{};
        UF uf(nodes, h * w);
        BitsetView above{words, w};
        bsv_fill<false>(above);
        u32 r = 0, id = 0;
        for (const auto& row : g)
        {
            bool left = false;
            for (u32 x = 0; x != w; ++x, ++id)
            {
                if (row[x] & 1)
                {
                    ++r;
                    if (!bsv_set<true>(above, x).changed)
                    {
                        r -= uf.merge(id, id - w);
                    }
                    if (left)
                    {
                        r -= uf.merge(id, id - 1);
                    }
                    left = true;
                }
                else
                {
                    bsv_set<false>(above, x);
                    left = false;
                }
            }
        }
        return r;
    }
};
