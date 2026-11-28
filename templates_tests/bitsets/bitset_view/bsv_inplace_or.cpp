#include "bitsets/bitset_view/bsv_inplace_or.hpp"

#include "bsv_test_support.hpp"

TEST(BitsetViews, InplaceOr)
{
    constexpr auto check = []<typename Word, std::size_t extent>
    {
        constexpr auto width = sizeof(Word) * 8;
        constexpr Word even_bits = static_cast<Word>(~Word{}) / 3;
        constexpr Word low_nibbles = static_cast<Word>(~Word{}) / 17;
        constexpr std::array<Word, 4> source{
            low_nibbles,
            low_nibbles,
            low_nibbles,
            low_nibbles};
        auto verify = [&](auto make_dst, auto src)
        {
            std::array<Word, 4> words{
                even_bits,
                even_bits,
                even_bits,
                even_bits};
            auto dst = make_dst(words.data());
            bsv_inplace_or(dst, src);
            bsv_inplace_or(dst, dst);
            for (std::size_t i = 0; i != words.size() * width; ++i)
            {
                const bool expected = i % 2 == 0 || (i < extent && i % 8 < 4);
                const bool actual = (words.at(i / width) >> (i % width)) & 1;
                if (actual != expected) return false;
            }
            return true;
        };
        return verify(
                   [](Word* p) { return BitsetView<Word, extent>{p}; },
                   BitsetView<const Word>{source.data(), extent}) &&
               verify(
                   [](Word* p) { return BitsetView<Word>{p, extent}; },
                   BitsetView<const Word, extent>{source.data()});
    };
    static_assert(bsv_check_words(check));
    EXPECT_TRUE(bsv_check_words(check));
}
