#include "solution_name.hpp"

class LC_SOLUTION_NAME()
{
public:
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static int solve();
};
