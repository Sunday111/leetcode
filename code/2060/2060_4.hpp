#include <algorithm>
#include <bitset>
#include <cassert>
#include <cctype>
#include <span>
#include <string_view>

#include "integral_aliases.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_4)
{
    struct Entry
    {
        char c;
        u32 wildcards[4];
        u32 num_wildcards;
    };

    // Bit kZero + d tracks the decoded length difference (first minus second).
    static constexpr u32 kZero = 999;
    using Debts = std::bitset<2 * kZero + 1>;
    static constexpr Debts kNegative = ~Debts{} >> (kZero + 1);
    static constexpr Debts kPositive = ~Debts{} << (kZero + 1);
    inline static Entry x[2][40];
    inline static Debts dp[41][41];

    static u32 parse(std::string_view s, Entry* out)
    {
        u32 count = 0;
        u32 n = s.size() & 63;
        u32 i = 0;
        while (i != n)
        {
            auto& e = out[count++];
            e = {};
            if (std::isalpha(s[i]))
            {
                e.c = s[i++];
            }
            else
            {
                assert(std::isdigit(s[i]));
                u32 digits[3]{};
                u32 num_digits = 0;
                while (i != n && std::isdigit(s[i]))
                {
                    u32 digit = (s[i++] - '0') & 15;
                    digits[num_digits++] = digit;
                }
                auto [a, b, c] = digits;

                if (num_digits == 1)
                {
                    e.wildcards[e.num_wildcards++] = a;
                }
                if (num_digits == 2)
                {
                    e.wildcards[e.num_wildcards++] = a + b;
                    e.wildcards[e.num_wildcards++] = 10 * a + b;
                }
                if (num_digits == 3)
                {
                    e.wildcards[e.num_wildcards++] = a + b + c;
                    e.wildcards[e.num_wildcards++] = 10 * a + b + c;
                    e.wildcards[e.num_wildcards++] = a + 10 * b + c;
                    e.wildcards[e.num_wildcards++] = 100 * a + 10 * b + c;
                }
            }
        }

        return count;
    }

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    bool possiblyEquals(std::string_view s1, std::string_view s2)
    {
        u32 n = parse(s1, x[0]), m = parse(s2, x[1]);
        for (u32 i = 0; i <= n; ++i) std::fill_n(dp[i], m + 1, Debts{});
        dp[0][0].set(kZero);

        for (u32 i = 0; i <= n; ++i)
        {
            for (u32 j = 0; j <= m; ++j)
            {
                const auto& debts = dp[i][j];
                if (debts.none()) continue;

                if (i != n)
                {
                    auto& a = x[0][i];
                    if (a.c)
                    {
                        dp[i + 1][j] |= (debts & kNegative) << 1;
                        if (debts[kZero] && j != m && a.c == x[1][j].c)
                        {
                            dp[i + 1][j + 1].set(kZero);
                        }
                    }
                    else
                    {
                        for (u32 w : std::span{a.wildcards, a.num_wildcards})
                        {
                            dp[i + 1][j] |= (debts & ~kPositive) << w;
                        }
                    }
                }

                if (j != m)
                {
                    auto& b = x[1][j];
                    if (b.c)
                    {
                        dp[i][j + 1] |= (debts & kPositive) >> 1;
                    }
                    else
                    {
                        for (u32 w : std::span{b.wildcards, b.num_wildcards})
                        {
                            dp[i][j + 1] |= (debts & ~kNegative) >> w;
                        }
                    }
                }
            }
        }

        return dp[n][m][kZero];
    }
};
