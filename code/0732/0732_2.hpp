#include "integral_aliases.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"

#ifdef LC_LOCAL_BUILD
struct MyCalendarThree_2
#else
struct MyCalendarThree
#endif
{
    struct Children
    {
        u16 left, right;
    };

    static constexpr u32 kMaxBookings = 400;
    static constexpr u32 kDepth = 30;
    // Only the two boundary paths need nodes.
    static constexpr u32 kCapacity = 1 + 2 * kDepth * kMaxBookings;
    inline static Children children[kCapacity];
    inline static u16 balance[kCapacity];

    u16 root = 0;
    u16 next_node = 1;
    u32 best = 0;

    // The gaps count uncovered positions at the two ends of this node.
    [[gnu::no_sanitize_address]]
    u32 upd(u16& id, u32 size, u32 left_gap, u32 right_gap) noexcept
    {
        if (!(left_gap | right_gap)) return 1;
        if (!id)
        {
            id = next_node++;
            children[id] = {};
            balance[id] = kMaxBookings;
        }

        u32 node = id;
        u32 half = size >> 1;
        u32 l = 0, r = 0;
        if (left_gap < half)
        {
            l =
                upd(children[node].left,
                    half,
                    left_gap,
                    right_gap > half ? right_gap - half : 0);
        }
        if (right_gap < half)
        {
            r =
                upd(children[node].right,
                    half,
                    left_gap > half ? left_gap - half : 0,
                    right_gap);
        }

        // Store left max minus right max, biased to keep it unsigned.
        u32 b = balance[node];
        balance[node] = (b + l - r) & 0xFFFF;
        // The maximum rises only if a previously leading child gained one.
        return (l & (b >= kMaxBookings)) | (r & (b <= kMaxBookings));
    }

    [[gnu::no_sanitize_address]]
    int book(int begin, int end) noexcept
    {
        constexpr u32 size = 1u << kDepth;
        best +=
            upd(root,
                size,
                static_cast<u32>(begin),
                size - static_cast<u32>(end));
        return static_cast<int>(best);
    }
};
