#include <string>
#include <string_view>
#include <vector>

#include "bitsets/bitset_view/bitset_view.hpp"
#include "bitsets/bitset_view/bsv_required_buffer_words.hpp"
#include "bitsets/bitset_view/bsv_set.hpp"
#include "integral_aliases.hpp"
#include "pyramid_bitset/pbs_add.hpp"
#include "pyramid_bitset/pbs_is_empty.hpp"
#include "pyramid_bitset/pbs_min.hpp"
#include "pyramid_bitset/pbs_remove.hpp"
#include "pyramid_bitset/pyramid_bitset.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_2)
{
    inline static constexpr u64 kCapacity = (1u << 20) * 2;
    inline static constexpr u64 kNumWords =
        bsv_required_buffer_words<u64>(kCapacity);
    inline static u64 words[kNumWords];
    inline static constexpr BitsetView<u64, kCapacity> bsv{words};

    using Touched = PyramidBitset<kNumWords>;
    inline static u64 buffer[Touched::kTotalWords];
    inline static constexpr Touched touched{buffer};

    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    std::vector<std::string> findRepeatedDnaSequences(std::string_view s)
    {
        constexpr u32 mm = (1 << 20) - 1;
        u32 n = s.size() & ~u32{};
        u32 i = 0;

        u32 mask = 0;

        // ASCII bits 1 and 2 uniquely identify all four characters.
        auto push = [&](char c)
        {
            mask = ((mask << 2) | ((c >> 1) & 3)) & mm;
        };

        while (i != n && i != 9)
        {
            push(s[i++]);
        }

        std::vector<std::string> r;
        r.reserve(s.size());

        while (i != n)
        {
            push(s[i++]);
            u32 u = 2 * mask;
            pbs_add(touched, (u >> Touched::kShift) & 0xFFFF);
            auto a = bsv_set<true>(bsv, u).changed;
            auto b = bsv_set<true>(bsv, u + 1, !a).changed;
            if (b)
            {
                r.push_back(std::string(s.substr(i - 10, 10)));
            }
        }

        while (!pbs_is_empty(touched))
        {
            auto word = pbs_min(touched);
            words[word] = 0;
            pbs_remove(touched, word);
        }

        return r;
    }
};
