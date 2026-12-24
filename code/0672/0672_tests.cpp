#include "0672.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::flipLights;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
1
1
2

2
1
3

3
1
4

1000
0
1

1
2
2

2
2
4

3
2
7

3
3
8

4
1
4

6
2
7

1000
1000
8
)");

using t0672 = SolutionTests<Solution>;

TEST_P(t0672, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.flipLights(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t0672,
    t0672::parameters(kCases.size()),
    t0672::name);
