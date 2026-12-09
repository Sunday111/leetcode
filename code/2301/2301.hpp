#include <string_view>
#include <vector>

#include "bitsets/bitset_view/bsv_get.hpp"
#include "bitsets/bitset_view/bsv_set.hpp"
#include "integral_aliases.hpp"
#include "solution_name.hpp"

class LC_SOLUTION_NAME()
{
public:
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static bool matchReplacement(
        std::string_view s,
        std::string_view sub,
        const std::vector<std::vector<char>>& mappings) noexcept
    {
        using Bitset = BitsetView<u64, 128>;
        u64 m[128][2]{};
        for (const auto& t : mappings)
        {
            bsv_set<true>(Bitset{m[t[0] & 127]}, t[1] & 127);
        }

        const u32 ns = s.size() & ~u32{}, nsub = sub.size() & ~u32{};
        for (u32 lim = ns - nsub + 1, i = 0; i != lim; ++i)
        {
            bool ok = true;
            for (u32 j = 0; j != nsub; ++j)
            {
                const u32 cs = s[i + j] & 127;
                const u32 csub = sub[j] & 127;
                if (cs != csub && !bsv_get(Bitset{m[csub]}, cs))
                {
                    ok = false;
                    break;
                }
            }
            [[unlikely]] if (ok)
            {
                return true;
            }
        }
        return false;
    }
};
