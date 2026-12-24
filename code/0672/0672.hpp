#include <algorithm>

#include "solution_name.hpp"

struct LC_SOLUTION_NAME()
{
    static constexpr auto flipLights(int n, int p) noexcept
    {
        n = std::min(n, 3);
        return std::min(1 << n, 1 + n * p);
    }
};
