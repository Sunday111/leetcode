#include <cstdlib>
#include <vector>

#include "solution_name.hpp"
#include "swp.hpp"

class LC_SOLUTION_NAME()
{
public:
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static auto maxProduct(std::vector<int>& nums) noexcept
    {
        int a{}, b{};
        for (int t : nums)
        {
            t = std::abs(t);
            swp(t, a, t > a);
            swp(a, b, a > b);
        }
        return long{a} * long{b} * 100000L;
    }
};
