#include "bitsets/bitset_view/bsv_required_buffer_words.hpp"

#include <limits>

#include "bsv_test_support.hpp"

TEST(BitsetViews, RequiredBufferWords)
{
    auto check = []<typename Word, std::size_t extent>
    {
        constexpr auto width = std::numeric_limits<Word>::digits;
        constexpr auto max = std::numeric_limits<std::size_t>::max();
        return bsv_required_buffer_words<Word>(extent) ==
                   (extent + width - 1) / width &&
               bsv_required_buffer_words<Word>(max) == max / width + 1;
    };
    static_assert(bsv_check_words(check));
}
