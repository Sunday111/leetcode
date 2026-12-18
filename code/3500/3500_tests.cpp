#include "3500.hpp"
#include "3500_2.hpp"
#include "3500_3.hpp"
#include "3500_4.hpp"
#include "3500_5.hpp"
#include "3500_6.hpp"
#include "3500_7.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::minimumCost;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
[3,1,4]
[4,6,6]
1
110
[4,8,5,1,14,2,2,12,1]
[7,2,8,4,2,2,1,1,2]
7
985
)");

using t3500 = SolutionTests<
    Solution,
    Solution_2,
    Solution_3,
    Solution_4,
    Solution_5,
    Solution_6,
    Solution_7>;

TEST_P(t3500, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.minimumCost(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t3500,
    t3500::parameters(kCases.size()),
    t3500::name);
