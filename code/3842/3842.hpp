#include <vector>

#include "pyramid_bitset/pbs_get.hpp"
#include "pyramid_bitset/pbs_make.hpp"
#include "pyramid_bitset/pbs_min.hpp"
#include "pyramid_bitset/pbs_remove.hpp"
#include "pyramid_bitset/pbs_required_buffer_words.hpp"
#include "pyramid_bitset/pbs_set.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

class LC_SOLUTION_NAME()
{
public:
    [[nodiscard]] static constexpr auto toggleLightBulbs(
        const std::vector<int>& bulbs) noexcept
    {
        u64 b_words[pbs_required_buffer_words<128>()]{};
        auto b = pbs_make<128>(b_words);

        u8 n = 0;
        for (int i : bulbs)
        {
            bool v = pbs_get(b, i & 0xFF);
            pbs_set(b, i & 0xFF, !v);
            n -= v;
            n += !v;
        }

        std::vector<int> r;
        r.reserve(n);
        while (n--)
        {
            auto i = pbs_min(b);
            pbs_remove(b, i);
            r.emplace_back(i);
        }

        return r;
    }
};
