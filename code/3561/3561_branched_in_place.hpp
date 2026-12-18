#include <cstdint>
#include <string>
#include <utility>

#include "solution_name.hpp"
#include "runtime/sync_stdio.hpp"

class LC_SOLUTION_NAME(_branched_in_place)
{
public:
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static std::string resultingString(std::string& s) noexcept
    {
        using u32 = uint32_t;
        char* x = s.data();
        u32 n = static_cast<u32>(s.size()), i = 1;
        auto adj = [](char a, char b)
        {
            return (0x8000'0080'0200'0002ULL >> ((a - b) & 63)) & 1;
        };
#pragma clang loop unroll_count(2)
        while (i < n && !adj(x[i - 1], x[i])) ++i;
        if (u32 l = i - 1; i < n)
        {
#pragma clang loop unroll_count(4)
            while (++i != n)
            {
                char c = x[i];
                if (l && adj(c, x[l - 1]))
                {
                    --l;
                }
                else
                {
                    x[l++] = c;
                }
            }
            s.erase(l);
        }
        return std::move(s);
    }
};
