#include <algorithm>
#include <string>
#include <vector>

#include "integral_aliases.hpp"
#include "radix_sort/radix_sort.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_4)
{
    static constexpr u32 idx_bits = 10;
    static constexpr u32 idx_mask = (1u << idx_bits) - 1u;
    static constexpr u32 bits_per_char = 5;
    static constexpr u32 max_str_len = 5;
    static constexpr u32 str_bits = bits_per_char * max_str_len;
    static u32 pack_str(const std::string& s) noexcept
    {
        u32 key = 0;
        for (auto it = s.rbegin(); it != s.rend(); ++it)
        {
            key = (key << bits_per_char) | (*it & 31);
        }
        return key;
    }

    static std::string unpack_str(u32 key)
    {
        std::string s;
        while (key)
        {
            s.push_back(static_cast<char>('a' - 1 + (key & 31)));
            key >>= bits_per_char;
        }
        return s;
    }

    [[gnu::target("arch=skylake"),
      gnu::flatten,
      gnu::no_sanitize_address,
      gnu::noinline]]
    static u32 find_key(u64* entries, u32 n, u32 k) noexcept
    {
        // Sort string bits; keep original index in the low bits.
        radix_sort<str_bits, 5, SortOrder::Ascending, 1000, idx_bits>(
            entries,
            n);

        u32 keys[1001];
        keys[n] = 0;
        u64 prev = n;
        for (u32 i = 0; i != n; ++i)
        {
            u64 curr = entries[i];
            u32 key = static_cast<u32>(curr >> idx_bits);
            u32 mask = -u32{key != (prev >> idx_bits)};
            keys[prev & idx_mask] &= mask;
            keys[curr & idx_mask] = key & mask;
            prev = curr;
        }

        u32 i = 0;
        while (std::min(n - i, k -= !!keys[i]))
        {
            ++i;
        }
        return keys[i];
    }

    [[gnu::target("arch=skylake"), gnu::flatten]]
    static std::string kthDistinct(std::vector<std::string>& arr, u32 k)
    {
        u64 entries[1001];
        u32 n = 0;
        for (const auto& s : arr)
        {
            entries[n] = (u64{pack_str(s)} << idx_bits) | n;
            ++n;
        }

        return unpack_str(find_key(entries, n, k));
    }
};
