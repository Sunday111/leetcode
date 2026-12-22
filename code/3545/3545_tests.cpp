#include "3545.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::minDeletion;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
"abc"
2
1

"aabb"
2
0

"yyyzz"
1
2


)");

using t3545 = SolutionTests<Solution>;

TEST_P(t3545, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.minDeletion(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t3545,
    t3545::parameters(kCases.size()),
    t3545::name);
