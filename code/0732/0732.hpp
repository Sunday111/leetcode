#include <algorithm>

#include "integral_aliases.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"

struct Node
{
    u32 cover = 0;
    u32 max = 0;
    u32 l = 0;
    u32 r = 0;
};

inline static constexpr u32 kMaxN = 100'000;

struct SegmentTree
{
    inline static Node nodes[kMaxN * 3];
    u32 next_node = 2;

    SegmentTree() { nodes[1] = {}; }

    u32 upd(u32 begin, u32 end)
    {
        upd(1, 0, ~u32{} >> 1, begin, end);
        return nodes[1].max;
    }

    void upd(u32 node, u32 lo, u32 hi, u32 begin, u32 end)
    {
        auto& x = nodes[node];
        if (begin <= lo && hi <= end)
        {
            ++x.cover;
            ++x.max;
            return;
        }

        u32 mid = lo + (hi - lo) / 2;
        if (begin < mid)
        {
            if (!x.l) nodes[x.l = next_node++] = {};
            upd(x.l, lo, mid, begin, end);
        }
        if (mid < end)
        {
            if (!x.r) nodes[x.r = next_node++] = {};
            upd(x.r, mid, hi, begin, end);
        }

        x.max = x.cover + std::max(nodes[x.l].max, nodes[x.r].max);
    }
};

class MyCalendarThree
{
public:
    SegmentTree st;

    int book(int begin, int end)
    {
        return static_cast<int>(
            st.upd(static_cast<u32>(begin), static_cast<u32>(end)));
    }
};
