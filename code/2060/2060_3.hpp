#include <algorithm>
#include <cassert>
#include <cctype>
#include <cstring>
#include <span>
#include <string_view>

#include "integral_aliases.hpp"
#include "pyramid_bitset/pbs_add.hpp"
#include "pyramid_bitset/pbs_get.hpp"
#include "pyramid_bitset/pbs_is_empty.hpp"
#include "pyramid_bitset/pbs_min.hpp"
#include "pyramid_bitset/pbs_next.hpp"
#include "pyramid_bitset/pyramid_bitset.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_3)
{
    struct Entry
    {
        char c;
        u32 wildcards[4];
        u32 num_wildcards;

        // a
        // 1: a

        // a b
        // 1: a + b
        // 2: 10a + b

        // a b c
        // 1: a + b + c
        // 2: 10a + b + c
        // 3: a + 10b + c
        // 4: 100a + 10b + c
    };

    using Debts = PyramidBitset<1000>;
    inline static Entry x[2][40];
    inline static u64 words[2][41][41][Debts::kTotalWords];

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
        u32 sizes[2]{parse(s1, x[0]), parse(s2, x[1])};
        u32 n = std::max(sizes[0], sizes[1]);
        for (u32 t = 0; t != 2; ++t)
        {
            for (u32 i = sizes[t]; i != n; ++i)
            {
                x[t][i] = Entry{0, {}, 1};
            }
            std::memset(words[t], 0, (n + 1) * sizeof(words[t][0]));
        }

        auto at = [](u32 t, u32 i, u32 j)
        {
            return Debts{words[t][i][j]};
        };
        auto mark = [&](u32 t, u32 i, u32 j, u32 debt)
        {
            pbs_add(at(t, i, j), debt & 0xFFFF);
        };

        mark(0, 0, 0, 0);
        mark(1, 0, 0, 0);

        for (u32 sum = 0; sum != 2 * n; ++sum)
        {
            for (u32 i = sum > n ? sum - n : 0; i < n && i <= sum; ++i)
            {
                u32 j = sum - i;
                for (u32 t = 0; t != 2; ++t)
                {
                    auto debts = at(t, i, j);
                    if (pbs_is_empty(debts)) continue;

                    auto& ei = x[t][i];
                    for (u32 debt = pbs_min(debts); debt != Debts::kCapacity;
                         debt = static_cast<u32>(pbs_next(debts, debt)))
                    {
                        if (ei.num_wildcards)
                        {
                            for (u32 w :
                                 std::span{ei.wildcards, ei.num_wildcards})
                            {
                                if (w <= debt) mark(t, i + 1, j, debt - w);
                                if (w >= debt) mark(!t, j, i + 1, w - debt);
                            }
                        }
                        else if (debt)
                        {
                            mark(t, i + 1, j, debt - 1);
                            if (debt == 1) mark(!t, j, i + 1, 0);
                        }
                        else if (j != n && ei.c == x[!t][j].c)
                        {
                            mark(t, i + 1, j + 1, 0);
                            mark(!t, j + 1, i + 1, 0);
                        }
                    }
                }
            }
        }

        return pbs_get(at(0, n, n), 0) || pbs_get(at(1, n, n), 0);
    }
};
