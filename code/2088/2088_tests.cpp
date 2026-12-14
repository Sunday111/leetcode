#include "2088.hpp"
#include "2088_2.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::countPyramids;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
[[0,1,1,0],[1,1,1,1]]                               2
[[1,1,1],[1,1,1]]                                   2
[[1,1,1,1,0],[1,1,1,1,1],[1,1,1,1,1],[0,1,0,0,1]]   13
)");

using t2088 = SolutionTests<Solution, Solution_2>;

TEST_P(t2088, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.countPyramids(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t2088,
    t2088::parameters(kCases.size()),
    t2088::name);
