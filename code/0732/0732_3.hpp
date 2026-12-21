#include <cstring>

#include "integral_aliases.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "signed_integral_aliases.hpp"

#ifdef LC_LOCAL_BUILD
struct MyCalendarThree_3  // NOLINT
#else
struct MyCalendarThree  // NOLINT
#endif
{
    i32 starts[400], ends[400];
    u32 counts[400];
    u32 n = 0, best = 0;
    i32 max_end = 0, max_start = 0, min_end = 1'000'000'000;

    [[gnu::target("arch=skylake"), gnu::no_sanitize("address", "undefined")]]
    int book(int begin, int end) noexcept
    {
        u32 count = 1, peak = best;
        if (begin >= max_start && begin < min_end)
        {
            count += n;
        }
        else if (begin < max_end)
        {
            // A peak starts at a booking start. The newest booking at a tied
            // start carries the full count for that time.
            u32 limit = (n + 7) & ~7u;
#pragma clang loop unroll_count(4)
            for (u32 i = 0; i != limit; ++i)
            {
                u32 later = starts[i] > begin;
                count += (ends[i] > begin) - later;
                counts[i] += later & (starts[i] < end);
                peak = peak > counts[i] ? peak : counts[i];
            }
        }

        // Empty intervals pad the last vector.
        if (!(n & 7))
        {
            std::memset(starts + n, 0, 32);
            std::memset(ends + n, 0, 32);
            std::memset(counts + n, 0, 32);
        }
        starts[n] = begin;
        ends[n] = end;
        counts[n++] = count;
        max_start = max_start > begin ? max_start : begin;
        max_end = max_end > end ? max_end : end;
        min_end = min_end < end ? min_end : end;
        best = peak > count ? peak : count;
        return static_cast<int>(best);
    }
};
