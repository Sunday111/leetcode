#include <string_view>

#include "bitsets/ctr_zero.hpp"
#include "bitsets/pop_lsb.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_5)
{
    struct Entry
    {
        u8 shifts[4];
        u8 count, before, after;
        char c;
    };

    // Debt d maps to bit 128 + floor(d / 9).
    struct Debts
    {
        u64 bits[4];

        void add_zero() { bits[2] |= 1; }

        bool has_zero(bool aligned) const { return aligned & bits[2]; }

        bool has_negative() const { return bits[0] | bits[1]; }

        bool has_nonnegative(u64 exclude_zero) const
        {
            return bits[3] | (bits[2] ^ exclude_zero);
        }

        void or_char_left(const Debts& src, bool carry)
        {
            auto l = src.bits[0], h = src.bits[1];
            bits[0] |= l << carry;
            bits[1] |= carry ? (h << 1) | (l >> 63) : h;
            bits[2] |= (h >> 63) & carry;
        }

        void or_char_right(const Debts& src, bool carry)
        {
            auto p = src.bits[2], q = src.bits[3];
            bits[2] |= carry ? (p >> 1) | (q << 63) : p;
            bits[3] |= q >> carry;
        }

        // Split the carry shifts so that a zero offset never shifts by 64.
        void or_shift_left(const Debts& src, u64 zero, u32 shift)
        {
            auto l = src.bits[0], h = src.bits[1];
            auto* dst = bits + (shift >> 6);
            u32 k = shift & 63;
            dst[0] |= l << k;
            dst[1] |= (h << k) | ((l >> 1) >> (63 - k));
            dst[2] |= (zero << k) | ((h >> 1) >> (63 - k));
        }

        void or_shift_right(const Debts& src, u32 shift)
        {
            auto p = src.bits[2], q = src.bits[3];
            auto* dst = bits + 1 - (shift >> 6);
            u32 k = shift & 63;
            dst[2] |= q >> k;
            dst[1] |= (p >> k) | ((q << 1) << (63 - k));
            dst[0] |= (p << 1) << (63 - k);
        }
    };
    inline static Entry x[2][41];
    inline static Debts dp[2][41];

    static u32 parse(const char* s, u32 n, Entry* out)
    {
        u32 k = 0, rem = 0;
        for (u32 i = 0; i < n;)
        {
            auto& e = out[k++];
            e.before = rem & 0xFF;
            char c = s[i++];
            if (c >= 'a')
            {
                e.c = c;
                ++rem;
            }
            else
            {
                e.c = 0;
                u32 a = (c - '0') & 15;
                u32 b = 0, last = 0;
                e.count = 1;
                if (i < n && s[i] < 'a')
                {
                    b = (s[i++] - '0') & 15;
                    e.count = 2;
                    if (i < n && s[i] < 'a')
                    {
                        last = (s[i++] - '0') & 15;
                        e.count = 4;
                    }
                }
                // Joining adjacent digits adds a multiple of nine.
                u32 sum = a + b + last;
                u32 q = (sum + rem) / 9;
                e.shifts[0] = q & 0xFF;
                e.shifts[1] = (q + a) & 0xFF;
                e.shifts[2] = (q + b) & 0xFF;
                e.shifts[3] = (q + 11 * a + b) & 0xFF;
                rem += sum;
            }
            rem %= 9;
            e.after = rem & 0xFF;
        }
        out[k].before = rem & 0xFF;
        out[k].c = 0;
        return k;
    }

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    bool possiblyEquals(std::string_view s1, std::string_view s2)
    {
        u32 n = parse(s1.data(), s1.size() & 63, x[0]);
        u32 m = parse(s2.data(), s2.size() & 63, x[1]);
        if (x[0][n].before != x[1][m].before) return false;
        u64 current = 1;
        dp[0][0].add_zero();
        for (u32 i = 0; i <= n && current; ++i)
        {
            auto& a = x[0][i];
            u64 following = 0;
            while (current)
            {
                u32 j = ctr_zero(current);
                current = pop_lsb(current);
                auto cell = dp[i & 1][j];
                dp[i & 1][j] = {};

                if (i == n && j == m) return cell.has_zero(true);
                auto& b = x[1][j];
                // Subtracting prefix lengths borrows one group of nine when
                // the first remainder is smaller.
                u32 borrow = a.before < b.before;
                bool aligned = a.before == b.before;
                u64 zero = cell.has_zero(aligned);

                if (zero && a.c && a.c == b.c)
                {
                    dp[!(i & 1)][j + 1].add_zero();
                    following |= u64{1} << (j + 1);
                }
                if (i < n && (cell.has_negative() || (zero && !a.c)))
                {
                    following |= u64{1} << j;
                    auto& next = dp[!(i & 1)][j];
                    if (a.c)
                    {
                        next.or_char_left(cell, a.after == b.before);
                    }
                    else
                    {
                        for (u32 k = 0; k < a.count; ++k)
                        {
                            next.or_shift_left(
                                cell,
                                zero,
                                a.shifts[k] + borrow - (a.after < b.before));
                        }
                    }
                }
                if (j < m && cell.has_nonnegative(b.c ? zero : 0))
                {
                    current |= u64{1} << (j + 1);
                    auto& next = dp[i & 1][j + 1];
                    if (b.c)
                    {
                        next.or_char_right(cell, aligned);
                    }
                    else
                    {
                        for (u32 k = 0; k < b.count; ++k)
                        {
                            next.or_shift_right(
                                cell,
                                b.shifts[k] + u32{a.before < b.after} - borrow);
                        }
                    }
                }
            }
            current = following;
        }
        return false;
    }
};
