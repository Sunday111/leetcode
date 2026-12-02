#pragma once

#include <string>
#include <string_view>
#include <utility>

#include "integral_aliases.hpp"

constexpr std::string_view rep = "roygbv";
constexpr u32 t = rep.size();

inline static constexpr auto part1 = [](std::string_view program)
{
    u32 f[127];
    for (u32 i = 0; i != t; ++i) f[rep[i]] = i;
    u32 i{}, p{};
    for (char c : program)
    {
        u32 k = f[c];
        u32 x = (t & -u32{k <= p}) + k - p;
        i += x;
        p += x;
        p -= t & -u32{p >= t};
    }
    return i;
};

inline static constexpr auto part2 = [](std::string_view program)
{
    constexpr std::string_view rep = "roygbv";
    constexpr u64 t = rep.size();

    u32 freq[26]{};
    for (char instr : program)
    {
        freq[instr - 'a'] += 1;
    }

    u32 rr[t];
    for (u32 i = 0; i != t; ++i)
    {
        rr[i] = freq[rep[i] - 'a'];
    }

    std::string out;
    out.reserve(program.size());
    u32 curr = 0;
    do
    {
        out.append(std::exchange(rr[curr], 0u), rep[curr]);

        u32 next = curr;
        for (u32 u = 1; u != t; ++u)
        {
            u32 i = (curr + u) % t;
            if (rr[i])
            {
                next = i;
            }
        }

        curr = next;
    } while (rr[curr]);

    return out;
};
