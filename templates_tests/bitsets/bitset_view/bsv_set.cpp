#include "bitsets/bitset_view/bsv_set.hpp"

#include "bsv_test_support.hpp"

TEST(BitsetViews, Set)
{
    auto check = []<typename Word, std::size_t extent>
    {
        constexpr auto width = sizeof(Word) * 8;
        std::array<Word, 3> words{};
        BitsetView<Word, extent> fixed{words.data()};
        BitsetView<Word> dynamic{words.data(), extent};
        for (std::size_t i = 0; i != extent; ++i)
        {
            std::array<Word, 3> expected{};
            expected.at(i / width) = static_cast<Word>(Word{1} << (i % width));
            if (bsv_set<true>(fixed, i, false).changed) return false;
            if (!bsv_set<true>(fixed, i).changed) return false;
            if (bsv_set<true>(fixed, i).changed) return false;
            if (words != expected)
            {
                return false;
            }
            if (bsv_set<false>(dynamic, i, false).changed) return false;
            if (!bsv_set<false>(dynamic, i).changed) return false;
            if (bsv_set<false>(dynamic, i).changed) return false;
            if (words != std::array<Word, 3>{})
            {
                return false;
            }
        }
        return true;
    };
    EXPECT_TRUE(bsv_check_words(check));
}

TEST(BitsetViews, SetReturnsUpdatedWordAndChangeFlag)
{
    auto check = []<typename Word, std::size_t extent>
    {
        constexpr auto width = sizeof(Word) * 8;
        constexpr Word ones = static_cast<Word>(-1);
        for (std::size_t i = 0; i != extent; ++i)
        {
            const Word mask = static_cast<Word>(Word{1} << (i % width));
            const Word cleared = static_cast<Word>(ones ^ mask);
            std::array<Word, 3> words{ones, ones, ones};
            BitsetView<Word, extent> fixed{words.data()};
            BitsetView<Word> dynamic{words.data(), extent};
            auto exercise = [&](auto bits)
            {
                auto expected = words;
                auto matches = [&](UpdateResult<Word> result, bool changed)
                {
                    return result.word == expected.at(i / width) &&
                           result.changed == changed && words == expected;
                };
                if (!matches(bsv_set<false>(bits, i, false), false))
                {
                    return false;
                }
                expected.at(i / width) = cleared;
                if (!matches(bsv_set<false>(bits, i), true)) return false;
                if (!matches(bsv_set<false>(bits, i), false)) return false;
                if (!matches(bsv_set<true>(bits, i, false), false))
                {
                    return false;
                }
                expected.at(i / width) = ones;
                if (!matches(bsv_set<true>(bits, i), true)) return false;
                return matches(bsv_set<true>(bits, i), false);
            };
            if (!exercise(fixed) || !exercise(dynamic)) return false;
        }
        return true;
    };
    static_assert(bsv_check_words(check));
    EXPECT_TRUE(bsv_check_words(check));
}
