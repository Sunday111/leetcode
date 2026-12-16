#include <vector>

#include "bitsets/bitset_grid_view/bsgv_set.hpp"
#include "bitsets/bitset_view/bitset_view.hpp"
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
    static constexpr u32 kMaxSide = 500;
    inline static Node nodes[kMaxSide * kMaxSide];
    inline static u64 words[bsv_required_buffer_words<u64>(kMaxSide)];
    inline static u32 q[kMaxSide * kMaxSide];
    inline static u64 land_words[bsv_required_buffer_words<u64>(
        (kMaxSide + 2) * (kMaxSide + 2))];
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 countSubIslands(
        std::vector<std::vector<int>>& g1,
        std::vector<std::vector<int>>& g2) noexcept
    {
        const u32 h = g1.size() & ~u32{}, w = g1[0].size() & ~u32{};
        UF uf(nodes, h * w);
        BitsetView above{words, w};
        bsv_fill<false>(above);
        for (u32 id{}; const auto& row : g1)
        {
            bool left = false;
            for (u32 x = 0; x != w; ++x, ++id)
            {
                if (row[x] & 1)
                {
                    if (!bsv_set<true>(above, x).changed)
                    {
                        uf.merge(id, id - w);
                    }
                    if (left)
                    {
                        uf.merge(id, id - 1);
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

        const u32 stride = w + 2;
        BitsetGridView land{BitsetView{land_words, stride * (h + 2)}, stride};
        bsv_fill<false>(land.bits);
        for (u32 y = 0; y != h; ++y)
        {
            for (u32 x = 0; x != w; ++x)
            {
                bsgv_set<true>(land, y + 1, x + 1, g2[y][x] != 0);
            }
        }
        u32 qs = 0;
        auto enqueue = [&](u32 x, u32 y)
        {
            const bool added = bsgv_set<false>(land, y + 1, x + 1).changed;
            q[qs] = (y << 16) | x;
            qs += added;
            return added;
        };
        auto dfs = [&] [[gnu::flatten]] (u32 sx, u32 sy)
        {
            if (!enqueue(sx, sy)) return false;
            const u32 orig_node = uf.find(sx + sy * w);
            bool ok = g1[sy][sx];

            while (qs)
            {
                const u32 pos = q[--qs], x = pos & 0xFFFF, y = pos >> 16;
                ok &= uf.find(y * w + x) == orig_node;

                enqueue(x + 1, y);
                enqueue(x - 1, y);
                enqueue(x, y + 1);
                enqueue(x, y - 1);
            }

            return ok;
        };

        u32 ans = 0;
        for (u32 y = 0; y != h; ++y)
        {
            for (u32 x = 0; x != w; ++x)
            {
                ans += dfs(x, y);
            }
        }
        return ans;
    }
};
