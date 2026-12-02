#pragma once

#include <string>
#include <string_view>
#include <utility>

#include "integral_aliases.hpp"

u32 part1(std::string_view program)
{
    constexpr std::string_view pattern = "roygbv";
    constexpr u32 n = pattern.size();
    u32 find[127];
    for (u32 i = 0; i != n; ++i) find[pattern[i]] = i;
    u32 i{}, p{};
    for (char next : program)
    {
        u32 k = find[next];
        i += (n & -u32{k <= p}) + k - p;
        p = k;
    }
    return i;
}

std::string part2(std::string_view program)
{
    constexpr std::string_view pattern = "roygbv";
    constexpr u32 n = pattern.size();

    u32 freq[26]{};
    for (char instr : program)
    {
        freq[instr - 'a'] += 1;
    }

    u32 fp[n];
    for (u32 i = 0; i != n; ++i)
    {
        fp[i] = freq[pattern[i] - 'a'];
    }

    std::string out;
    out.reserve(program.size());
    u32 curr = 0;
    do
    {
        out.append(std::exchange(fp[curr], 0u), pattern[curr]);

        u32 next = curr;
        for (u32 u = 1; u != n; ++u)
        {
            u32 i = (curr + u) % n;
            if (fp[i]) next = i;
        }

        curr = next;
    } while (fp[curr]);

    return out;
}
