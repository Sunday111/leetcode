#include "1791.hpp"
#include "1791_2.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::findCenter;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
[[1,2],[2,3],[4,2]]         2
[[1,2],[5,1],[1,3],[1,4]]   1
)");

using t1791 = SolutionTests<Solution, Solution_2>;

TEST_P(t1791, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.findCenter(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t1791,
    t1791::parameters(kCases.size()),
    t1791::name);
