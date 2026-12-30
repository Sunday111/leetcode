#include <string>
#include <string_view>
#include <vector>

#include "bitsets/bitset_view/bitset_view.hpp"
#include "bitsets/bitset_view/bsv_fill.hpp"
#include "bitsets/bitset_view/bsv_required_buffer_words.hpp"
#include "bitsets/bitset_view/bsv_set.hpp"
#include "integral_aliases.hpp"
#include "runtime/asan_default_options.hpp"
#include "runtime/sync_stdio.hpp"
#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_3)
{
    inline static constexpr u64 kCapacity = (1u << 20) * 2;
    inline static constexpr u64 kNumWords =
        bsv_required_buffer_words<u64>(kCapacity);
    inline static u64 words[kNumWords];
    inline static constexpr BitsetView<u64, kCapacity> bsv{words};

    // Each reported sequence accounts for at least two windows.
    inline static u32 offsets[50'000];

    [[gnu::target("arch=skylake"),
      gnu::flatten,
      gnu::no_sanitize_address,
      gnu::noinline]]
    static u32 scan(const char* s, u32 n) noexcept
    {
        constexpr u32 mm = (1 << 20) - 1;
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

        u32 count = 0;

        if (i != n)
        {
            bsv_fill<false>(bsv);
        }
        while (i != n)
        {
            push(s[i++]);
            u32 u = 2 * mask;
            auto a = bsv_set<true>(bsv, u).changed;
            auto b = bsv_set<true>(bsv, u + 1, !a).changed;
            if (b)
            {
                offsets[count++] = i - 10;
            }
        }

        return count;
    }

    [[gnu::target("arch=skylake"), gnu::flatten]]
    std::vector<std::string> findRepeatedDnaSequences(std::string_view s)
    {
        const char* data = s.data();
        u32 count = scan(data, s.size() & ~u32{});
        std::vector<std::string> r;
        r.reserve(count);
        for (u32 i = 0; i != count; ++i)
        {
            r.emplace_back(data + offsets[i], 10);
        }
        return r;
    }
};
