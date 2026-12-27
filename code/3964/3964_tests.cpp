#include "3964.hpp"
#include "3964_2.hpp"
#include "3964_3.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::minLights;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
[0,0,0,0]
2

[0,0,0,2,0]
1


)");

using t3964 = SolutionTests<Solution, Solution_2, Solution_3>;

TEST_P(t3964, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.minLights(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t3964,
    t3964::parameters(kCases.size()),
    t3964::name);
