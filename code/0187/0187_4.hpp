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

struct LC_SOLUTION_NAME(_4)
{
    inline static constexpr u64 kCapacity = (1u << 20) * 2;
    inline static constexpr u64 kNumWords =
        bsv_required_buffer_words<u64>(kCapacity);
    inline static u64 words[kNumWords];
    inline static constexpr BitsetView<u64, kCapacity> bsv{words};

    // Each reported sequence accounts for at least two windows.
    inline static u32 offsets[50'000];
    static constexpr u32 kSparseLimit = 4096;

    template <bool sparse>
    [[gnu::target("arch=skylake"),
      gnu::flatten,
      gnu::no_sanitize_address,
      gnu::noinline]]
    static u32 scan(const char* s, u32 n) noexcept
    {
        if (n <= 10)
        {
            return 0;
        }

        // Keep bit 0 free for the second flag by using ASCII bits 1 and 2.
        u32 mask = 0;
        auto push = [&](char c)
        {
            mask = (mask << 2) | (c & 6);
        };
        for (u32 i = 0; i != 9; ++i)
        {
            push(s[i]);
        }

        u32 count = 0;
        // Reuse the unused tail of offsets for touched word indices.
        auto* touched = offsets + kSparseLimit / 2;
#pragma clang loop unroll_count(8)
        for (u32 i = 9; i != n; ++i)
        {
            push(s[i]);
            u32 bit = mask & (kCapacity - 2);
            if constexpr (sparse)
            {
                touched[i] = bit >> 6;
            }
            bool fresh = bsv_set<true>(bsv, bit).changed;
            bool report = bsv_set<true>(bsv, bit + 1, !fresh).changed;
            offsets[count] = i - 9;
            count += report;
        }

        if constexpr (sparse)
        {
            for (u32 i = 9; i != n; ++i)
            {
                words[touched[i]] = 0;
            }
        }
        else
        {
            bsv_fill<false>(bsv);
        }
        return count;
    }

    [[gnu::target("arch=skylake"), gnu::flatten]]
    std::vector<std::string> findRepeatedDnaSequences(std::string_view s)
    {
        const char* data = s.data();
        u32 n = s.size() & ~u32{};
        u32 count =
            n <= kSparseLimit ? scan<true>(data, n) : scan<false>(data, n);
        std::vector<std::string> r;
        r.reserve(count);
        for (u32 i = 0; i != count; ++i)
        {
            r.emplace_back(data + offsets[i], 10);
        }
        return r;
    }
};
