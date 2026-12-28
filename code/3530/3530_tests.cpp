#include "3530.hpp"
#include "3530_2.hpp"
#include "3530_3.hpp"
#include "3530_4.hpp"
#include "3530_5.hpp"
#include "3530_6.hpp"
#include "3530_7.hpp"
#include "3530_8.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::maxProfit;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
2
[[0,1]]
[2,3]
8

3
[[0,1],[0,2]]
[1,6,3]
25


)");

using t3530 = SolutionTests<
    Solution,
    Solution_2,
    Solution_3,
    Solution_4,
    Solution_5,
    Solution_6,
    Solution_7,
    Solution_8>;

TEST_P(t3530, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.maxProfit(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t3530,
    t3530::parameters(kCases.size()),
    t3530::name);
