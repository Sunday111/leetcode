#include "1905.hpp"
#include "1905_bfs.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::countSubIslands;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
[[1,1,1,0,0],[0,1,1,1,1],[0,0,0,0,0],[1,0,0,0,0],[1,1,0,1,1]]
[[1,1,1,0,0],[0,0,1,1,1],[0,1,0,0,0],[1,0,1,1,0],[0,1,0,1,0]]
3
[[1,0,1,0,1],[1,1,1,1,1],[0,0,0,0,0],[1,1,1,1,1],[1,0,1,0,1]]
[[0,0,0,0,0],[1,1,1,1,1],[0,1,0,1,0],[0,1,0,1,0],[1,0,0,0,1]]
2
)");

using t1905 = SolutionTests<Solution, Solution_bfs>;

TEST_P(t1905, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.countSubIslands(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t1905,
    t1905::parameters(kCases.size()),
    t1905::name);
