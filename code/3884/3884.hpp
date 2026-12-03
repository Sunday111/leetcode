#include <string_view>

#include "solution_name.hpp"

class LC_SOLUTION_NAME()
{
public:
    static int firstMatchingIndex(std::string_view s) noexcept
    {
        for (size_t i = 0, j = s.size() - 1; i <= j; ++i, --j)
        {
            if (s[i] == s[j]) return static_cast<int>(i);
        }
        return -1;
    }
};
