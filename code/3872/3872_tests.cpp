#include "3872.hpp"
#include "3872_2.hpp"
#include "3872_3.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::longestArithmetic;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
[9,7,5,10,1]
5

[1,2,6,7]
3


)");

using t3872 = SolutionTests<Solution, Solution_2, Solution_3>;

TEST_P(t3872, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.longestArithmetic(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t3872,
    t3872::parameters(kCases.size()),
    t3872::name);
