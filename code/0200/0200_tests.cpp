#include "0200.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::numIslands;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
[["1","1","1","1","0"],["1","1","0","1","0"],["1","1","0","0","0"],["0","0","0","0","0"]] 1
[["1","1","0","0","0"],["1","1","0","0","0"],["0","0","1","0","0"],["0","0","0","1","1"]] 3
)");

using t0200 = SolutionTests<Solution>;

TEST_P(t0200, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.numIslands(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t0200,
    t0200::parameters(kCases.size()),
    t0200::name);
