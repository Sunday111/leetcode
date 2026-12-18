#include <algorithm>
#include <cstdint>
#include <vector>

#include "solution_name.hpp"
#include "runtime/sync_stdio.hpp"

struct LC_SOLUTION_NAME(_5)
{
    using u32 = std::uint32_t;
    [[gnu::always_inline]] static u32 max(u32 x, u32 y)
    {
        return x > y ? x : y;
    }
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 longestArithmetic(std::vector<int>& nums)
    {
        auto a = reinterpret_cast<u32*>(&*nums.begin());
        u32 n = nums.size() & ~u32{};

        // One edit changes the second differences by x, -2x, x.
        // At either end of the subarray, only part of that pattern remains.
        auto second = [a] [[gnu::always_inline]] (u32 i)
        {
            return a[i] + a[i + 2] - 2 * a[i + 1];
        };
        if (n == 4)
        {
            u32 x = second(0), y = second(1);
            return 3u +
                   ((x == 0) | (y == 0) | (x + 2 * y == 0) | (2 * x + y == 0));
        }
        u32 end = n - 2;
        u32 best = 3;
        using Vec = u32 __attribute__((vector_size(32)));
        auto load = [a] [[gnu::always_inline]] (u32 j, Vec & v)
        {
            __builtin_memcpy(&v, a + j, sizeof(v));
        };
        auto mask = [] [[gnu::always_inline]] (auto&& v)
        {
            using Bits = bool __attribute__((ext_vector_type(8)));
            return u32{__builtin_bit_cast(
                std::uint8_t,
                __builtin_convertvector(v, Bits))};
        };
        auto nonzero = [&] [[gnu::always_inline]] (u32 j)
        {
            Vec x, y, z;
            load(j, x);
            load(j + 1, y);
            load(j + 2, z);
            return mask(x + z != 2 * y);
        };
        auto run_end = [&] [[gnu::always_inline]] (u32 j)
        {
            while (j + 8 <= end)
            {
                u32 bits = nonzero(j);
                if (bits) return j + static_cast<u32>(__builtin_ctz(bits));
                j += 8;
            }
            while (j != end && !second(j)) ++j;
            return j;
        };

        // Try to extend a run of zeros through a repair at either end.
        auto check = [&](u32 start)
        {
            u32 stop = run_end(start + 1);
            u32 len = stop - start;
            // A longer run on the other side will be checked in its own turn.
            if (2 * len + 5 <= best) return;
            best = max(best, len + 3);
            if (start >= 2 && second(start - 2) + 2 * second(start - 1) == 0)
            {
                u32 l = start - 2;
                if (l && second(l - 1) == second(start - 1))
                {
                    --l;
                    while (l >= 8 && !nonzero(l - 8)) l -= 8;
                    while (l && second(l - 1) == 0) --l;
                }
                best = max(best, stop - l + 2);
            }
            if (stop + 1 < end && 2 * second(stop) + second(stop + 1) == 0)
            {
                u32 r = stop + 2;
                if (r < end && second(r) == second(stop))
                {
                    r = run_end(r + 1);
                }
                best = max(best, r - start + 2);
            }
        };
        u32 i = 0, carry = 0;
#pragma clang loop unroll_count(4)
        for (; i + 10 <= end; i += 8)
        {
            Vec a0, a1, a2;
            load(i, a0);
            load(i + 1, a1);
            load(i + 2, a2);
            Vec x = a0 + a2 - 2 * a1;
            u32 zeros = mask(x == 0);
            // Without a zero, the longest repairable subarray has length 5.
            if (best < 5)
            {
                Vec a3, a4;
                load(i + 3, a3);
                load(i + 4, a4);
                Vec y = a1 + a3 - 2 * a2, z = a2 + a4 - 2 * a3;
                u32 p = mask(2 * x + y == 0);
                if (p & mask(x == z))
                {
                    best = 5;
                }
                else if (p | mask(x + 2 * y == 0))
                {
                    best = 4;
                }
            }
            // Keep five bits across blocks so each start has a predecessor
            // and four following bits for the length checks below.
            u32 bits = (zeros << 5) | carry;
            carry = bits >> 8;
            u32 starts = (bits & ~(bits << 1)) & 0x1FE;
            if (best >= 7) starts &= bits >> 1;
            if (best >= 9) starts &= bits >> 2;
            if (best >= 11) starts &= bits >> 3;
            if (best >= 13) starts &= bits >> 4;
            while (starts)
            {
                check(i - 5 + static_cast<u32>(__builtin_ctz(starts)));
                starts &= starts - 1;
            }
            if (best >= n) return n;
        }
        if (i) i -= 4;
        for (; i != end; ++i)
        {
            if (!second(i) && (!i || second(i - 1))) check(i);
            if (i + 1 == end || best >= 5) continue;
            if (2 * second(i) + second(i + 1) == 0)
            {
                best = i + 2 < end && second(i + 2) == second(i) ? 5 : 4;
            }
            else if (second(i) + 2 * second(i + 1) == 0)
            {
                best = 4;
            }
        }
        return std::min(best, n);
    }
};
