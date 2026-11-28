#include "bitsets/bitset_view/bsv_intersects.hpp"

#include "bsv_test_support.hpp"

TEST(BitsetViews, Intersects)
{
    constexpr auto check = []<typename Word, std::size_t extent>
    {
        constexpr auto width = sizeof(Word) * 8;
        constexpr Word even = static_cast<Word>(~Word{}) / 3;
        constexpr Word odd = static_cast<Word>(~even);
        std::array<Word, 4> left{even, even, even, even};
        std::array<Word, 4> right{odd, odd, odd, odd};
        const BitsetView<const Word, extent> lhs{left.data()};
        const BitsetView<Word> rhs{right.data(), extent};
        if (bsv_intersects(lhs, rhs) || bsv_intersects(rhs, lhs)) return false;
        for (std::size_t i = 0; i != left.size() * width; ++i)
        {
            const Word bit = static_cast<Word>(Word{1} << (i % width));
            auto& word = (i % 2 == 0 ? right : left).at(i / width);
            word |= bit;
            if (bsv_intersects(lhs, rhs) != (i < extent)) return false;
            word ^= bit;
        }
        return true;
    };
    static_assert(bsv_check_words(check));
    EXPECT_TRUE(bsv_check_words(check));
}
