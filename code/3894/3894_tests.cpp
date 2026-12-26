#include "3894.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::trafficSignal;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
60
"Red"

5
"Invalid"

0
"Green"

1
"Invalid"

29
"Invalid"

30
"Orange"

31
"Red"

90
"Red"

91
"Invalid"

1000
"Invalid"
)");

using t3894 = SolutionTests<Solution>;

TEST_P(t3894, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.trafficSignal(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t3894,
    t3894::parameters(kCases.size()),
    t3894::name);
