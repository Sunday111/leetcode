#include <cassert>
#include <cctype>
#include <string_view>
#include <tuple>
#include <unordered_set>
#include <vector>

#include "integral_aliases.hpp"
#include "solution_name.hpp"

// i1, i2, widlcard1, wildcard2
using State = std::tuple<u32, u32, u32, u32>;

struct StateHasher
{
    u64 operator()(const State& state) const noexcept
    {
        const auto& [i1, i2, w1, w2] = state;
        u64 r = i1;
        constexpr u64 magic = 0x9e3779b97f4a7c15;
        r ^= i2 + magic + (r << 6) + (r >> 2);
        r ^= w1 + magic + (r << 6) + (r >> 2);
        r ^= w2 + magic + (r << 6) + (r >> 2);
        return r;
    }
};

struct LC_SOLUTION_NAME()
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

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    bool possiblyEquals(std::string_view s1, std::string_view s2)
    {
        auto x1 = parse(s1);
        u32 n1 = static_cast<u32>(x1.size());
        auto x2 = parse(s2);
        u32 n2 = static_cast<u32>(x2.size());

        std::unordered_set<State, StateHasher> bad;
        return
            [&](this auto&& dfs, u32 i1, u32 i2, u32 debt1, u32 debt2) -> bool
        {
            assert(debt1 < 1000);
            assert(debt2 < 1000);
            if (bad.emplace(i1, i2, debt1, debt2).second)
            {
                if (debt1)
                {
                    assert(debt2 == 0);
                    if (i1 == n1) return false;
                    auto& e1 = x1[i1];

                    if (e1.c)
                    {
                        return dfs(i1 + 1, i2, debt1 - 1, debt2);
                    }

                    for (u32 j = 0; j != e1.num_wildcards; ++j)
                    {
                        u32 k = e1.wildcards[j];
                        if (k <= debt1)
                        {
                            if (dfs(i1 + 1, i2, debt1 - k, debt2))
                            {
                                return true;
                            }
                        }
                        else
                        {
                            if (dfs(i1 + 1, i2, 0, k - debt1))
                            {
                                return true;
                            }
                        }
                    }
                }
                else if (debt2)
                {
                    if (i2 == n2) return false;
                    auto& e2 = x2[i2];

                    if (e2.c)
                    {
                        return dfs(i1, i2 + 1, debt1, debt2 - 1);
                    }

                    for (u32 j = 0; j != e2.num_wildcards; ++j)
                    {
                        u32 k = e2.wildcards[j];
                        if (k <= debt2)
                        {
                            if (dfs(i1, i2 + 1, debt1, debt2 - k))
                            {
                                return true;
                            }
                        }
                        else
                        {
                            if (dfs(i1, i2 + 1, k - debt2, 0))
                            {
                                return true;
                            }
                        }
                    }
                }
                else
                {
                    if (i1 == n1 && i2 == n2) return true;

                    if (i1 == n1 || i2 == n2) return false;

                    // Both have something
                    // Prioritize wildcards
                    auto &e1 = x1[i1], &e2 = x2[i2];
                    u32 k1 = e1.num_wildcards, k2 = e2.num_wildcards;
                    if (k1)
                    {
                        for (u32 j = 0; j != k1; ++j)
                        {
                            if (dfs(i1 + 1, i2, 0, e1.wildcards[j]))
                            {
                                return true;
                            }
                        }
                    }
                    else if (k2)
                    {
                        for (u32 j = 0; j != k2; ++j)
                        {
                            if (dfs(i1, i2 + 1, e2.wildcards[j], 0))
                            {
                                return true;
                            }
                        }
                    }
                    else if (e1.c == e2.c)
                    {
                        return dfs(i1 + 1, i2 + 1, 0, 0);
                    }
                }
            }

            return false;
        }(0, 0, 0, 0);
    }
};
