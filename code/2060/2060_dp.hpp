#include <algorithm>
#include <bitset>
#include <cassert>
#include <cctype>
#include <span>
#include <string_view>
#include <vector>

#include "integral_aliases.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_dp)
{
    static bool canGetLength(u32 req, std::string_view s, u32 i)
    {
        while (req && i != s.size() && std::isalpha(s[i])) ++i, --req;
        if (i == s.size()) return req == 0;

        u32 num = 0;
        while (i != s.size() && std::isdigit(s[i]))
        {
            num *= 10;
            num += (s[i] - '0') & 15;
            if (num > req) break;
            if (canGetLength(req - num, s, i + 1))
            {
                return true;
            }
            ++i;
        }

        return false;
    }

    struct Entry
    {
        char c = 0;
        u32 wildcards[4]{};
        u32 num_wildcards = 0;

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

    static std::vector<Entry> parse(std::string_view s)
    {
        std::vector<Entry> x;
        u32 n = s.size() & 63;
        u32 i = 0;
        while (i != n)
        {
            if (std::isalpha(s[i]))
            {
                x.emplace_back(Entry{.c = s[i++]});
            }
            else
            {
                assert(std::isdigit(s[i]));
                auto& e = x.emplace_back();
                u32 digits[3];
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

        return x;
    }

    struct SourceState
    {
        std::bitset<1000> debt_bs;
        void mark_reachable(u32 debt) { debt_bs[debt] = true; }
    };

    struct IndexState
    {
        u64 reachable{};
        SourceState src[41];

        void mark_reachable_from(u32 index, u32 debt)
        {
            src[index].mark_reachable(debt);
            reachable |= u64{1} << index;
        }
    };

    struct StringState
    {
        void mark_reachable_from(u32 index, u32 another_index, u32 debt)
        {
            indices[index].mark_reachable_from(another_index, debt);
        }
        IndexState indices[41];
    };

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    bool possiblyEquals(std::string_view s1, std::string_view s2)
    {
        std::vector<Entry> x[2]{parse(s1), parse(s2)};

        u32 n = static_cast<u32>(std::max(x[0].size(), x[1].size()));
        x[0].resize(n, Entry{.wildcards{}, .num_wildcards = 1});
        x[1].resize(n, Entry{.wildcards{}, .num_wildcards = 1});

        StringState states[2];
        states[0].mark_reachable_from(0, 0, 0);
        states[1].mark_reachable_from(0, 0, 0);

        for (u32 sum = 0; sum != 2 * n; ++sum)
        {
            for (u32 i = sum > n ? sum - n : 0; i < n && i <= sum; ++i)
            {
                u32 j = sum - i;
                for (u32 t = 0; t != 2; ++t)
                {
                    auto& this_state = states[t].indices[i];
                    if (!(this_state.reachable & (u64{1} << j))) continue;

                    auto& ei = x[t][i];
                    auto& debts = this_state.src[j].debt_bs;

                    if (ei.num_wildcards)
                    {
                        for (u32 debt = 0; debt != 1000; ++debt)
                        {
                            if (!debts[debt]) continue;
                            for (u32 w :
                                 std::span{ei.wildcards, ei.num_wildcards})
                            {
                                if (w <= debt)
                                {
                                    states[t].mark_reachable_from(
                                        i + 1,
                                        j,
                                        debt - w);
                                }
                                if (w >= debt)
                                {
                                    states[!t].mark_reachable_from(
                                        j,
                                        i + 1,
                                        w - debt);
                                }
                            }
                        }
                    }
                    else
                    {
                        if (j != n && debts[0])
                        {
                            // match characters
                            auto& ej = x[!t][j];
                            if (ej.c == ei.c)
                            {
                                states[t].mark_reachable_from(i + 1, j + 1, 0);
                                states[!t].mark_reachable_from(j + 1, i + 1, 0);
                            }
                        }
                        if (debts[1])
                        {
                            states[!t].mark_reachable_from(j, i + 1, 0);
                            states[t].mark_reachable_from(i + 1, j, 0);
                        }
                        for (u32 debt = 2; debt != 1000; ++debt)
                        {
                            if (debts[debt])
                            {
                                states[t].mark_reachable_from(
                                    i + 1,
                                    j,
                                    debt - 1);
                            }
                        }
                    }
                }
            }
        }

        return states[0].indices[n].src[n].debt_bs[0] ||
               states[1].indices[n].src[n].debt_bs[0];
    }
};
