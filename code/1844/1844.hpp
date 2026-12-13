#include <string>

#include "namespaces.hpp"
#include "solution_name.hpp"

class LC_SOLUTION_NAME()
{
public:
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    std::string replaceDigits(std::string& s)
    {
        for (auto x : s | stdv::chunk(2))
        {
            x[1] += x[0] - '0';  // NOLINT
        }
        return std::move(s);
    }
};
