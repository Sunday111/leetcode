#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>

#include "integral_aliases.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_2)
{
    static u32 pack_str(const std::string& s) noexcept
    {
        u32 key = 0;
        for (auto it = s.rbegin(); it != s.rend(); ++it)
        {
            key = (key << 5) | (*it & 31);
        }
        return key;
    }

    static std::string unpack_str(u32 key)
    {
        std::string s;
        while (key)
        {
            s.push_back(static_cast<char>('a' - 1 + (key & 31)));
            key >>= 5;
        }
        return s;
    }

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static std::string kthDistinct(std::vector<std::string>& arr, u32 k)
    {
        std::unordered_map<u32, u32> first;
        first.reserve(arr.size());
        u32 keys[1001], n = 0;
        for (const auto& s : arr)
        {
            u32 key = pack_str(s);
            auto& i = first.try_emplace(key, n).first->second;
            if (i == n)
            {
                keys[n++] = key;
            }
            else
            {
                keys[i] = 0;
            }
        }
        u32 i = keys[n] = 0;
        while (std::min(n - i, k -= !!keys[i])) ++i;
        return unpack_str(keys[i]);
    }
};
