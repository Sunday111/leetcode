#include "2262.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::appealSum;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
"abbca"
28

"code"
20

"z"
1

"aaaa"
10

"abab"
16

"abcabc"
46

"azzzza"
30

"abcdefghijklmnopqrstuvwxyz"
3276
)");

using t2262 = SolutionTests<Solution>;

TEST_P(t2262, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.appealSum(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t2262,
    t2262::parameters(kCases.size()),
    t2262::name);
