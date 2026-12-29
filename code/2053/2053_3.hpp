#include <algorithm>
#include <string>
#include <vector>

#include "integral_aliases.hpp"
#include "radix_sort/radix_sort_indices_by.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_3)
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
        u32 keys[1001], order[1001], n = 0;
        for (const auto& s : arr)
        {
            keys[n] = pack_str(s);
            order[n] = n;
            ++n;
        }

        radix_sort_indices_by<25, 5, SortOrder::Ascending, 1000>(
            order,
            n,
            [&](u32 i) { return keys[i]; });

        // Clear duplicate keys in place so the final scan follows input order.
        order[n] = n;
        keys[n] = 0;
        u32 previous = 0;
        for (u32 i = 0; i != n; ++i)
        {
            u32& key = keys[order[i]];
            u32 current = key;
            if (current == previous || current == keys[order[i + 1]])
            {
                key = 0;
            }
            previous = current;
        }

        u32 i = 0;
        while (std::min(n - i, k -= !!keys[i]))
        {
            ++i;
        }
        return unpack_str(keys[i]);
    }
};
