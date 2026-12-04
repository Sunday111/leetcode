#include <cstdint>
#include <cstdlib>
#include <string>
#include <utility>

#include "solution_name.hpp"

class LC_SOLUTION_NAME(_branchless)
{
public:
    using u32 = uint32_t;
    inline static char u[100'001];
    static auto resultingString(std::string& s)
    {
        u32 size = 0;
        for (char c : s)
        {
            u32 d = std::abs(c - u[size]) & 127;
            u[size + 1] = c;
            size += 1 - 2 * (d == 1 || d == 25);
        }
        s.assign(u + 1, size);
        return std::move(s);
    }
};
