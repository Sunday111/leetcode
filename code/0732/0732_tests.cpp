#include <string_view>
#include <tuple>
#include <vector>

#include "0732.hpp"
#include "0732_2.hpp"
#include "0732_3.hpp"
#include "gtest/gtest.h"
#include "integral_aliases.hpp"
#include "test_cases_helpers.hpp"

using Inputs =
    std::tuple<std::vector<std::string_view>, std::vector<std::vector<int>>>;
static const auto kCases =
    parse_test_cases_with_types<Inputs, std::vector<int>>(R"(
["MyCalendarThree","book","book","book","book","book","book"]
[[],[10,20],[50,60],[10,40],[5,15],[5,10],[25,55]]
[1,1,2,3,3,3]
)");

TEST(t0732, Test)
{
    for (const auto& [inputs, expected] : kCases)
    {
        const auto& [calls, args] = inputs;
        ASSERT_EQ(calls.size(), expected.size() + 1);
        ASSERT_EQ(args.size(), calls.size());
        ASSERT_EQ(calls[0], "MyCalendarThree");
        ASSERT_TRUE(args[0].empty());

        MyCalendarThree calendar;
        MyCalendarThree_2 calendar2;
        MyCalendarThree_3 calendar3;
        for (u32 i = 1; i != calls.size(); ++i)
        {
            ASSERT_EQ(calls[i], "book");
            ASSERT_EQ(args[i].size(), 2u);
            EXPECT_EQ(calendar.book(args[i][0], args[i][1]), expected[i - 1])
                << "Call " << i;
            EXPECT_EQ(calendar2.book(args[i][0], args[i][1]), expected[i - 1])
                << "Call " << i;
            EXPECT_EQ(calendar3.book(args[i][0], args[i][1]), expected[i - 1])
                << "Call " << i;
        }
    }
}
