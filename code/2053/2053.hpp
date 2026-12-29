#include <string>
#include <unordered_map>
#include <vector>

#include "integral_aliases.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME()
{
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    std::string kthDistinct(std::vector<std::string>& arr, u32 k)
    {
        std::unordered_map<std::string, u32> m;
        std::string keys[1001];
        u32 n = 0;
        for (auto& s : arr)
        {
            auto [it, fresh] = m.try_emplace(s, n);
            if (fresh)
            {
                keys[n++] = s;
            }
            else
            {
                keys[it->second] = "";
            }
        }

        for (u32 i = 0; i != n; ++i)
        {
            auto& s = keys[i];
            if (s.size())
            {
                if (!--k)
                {
                    return s;
                }
            }
        }

        return {};
    }
};
