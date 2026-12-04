#pragma once

#include <string_view>

#include "integral_aliases.hpp"

inline static constexpr auto solution = [](std::string_view s) -> u32
{
    const u32 n = static_cast<u32>(s.size());
    for (u32 l = 1; l != n; ++l)
    {
        bool ok = true;
        for (u32 offset = 0; offset != l; ++offset)
        {
            u32 i = offset;
            while (i < n && s[i] == '?') i += l;

            if (i < n)
            {
                char c = s[i];
                while (i < n && (s[i] == c || s[i] == '?'))
                {
                    i += l;
                }

                if (i < n)
                {
                    ok = false;
                    break;
                }
            }
        }

        if (ok) return l;
    }

    return n;
};
