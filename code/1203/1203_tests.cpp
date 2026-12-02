#include "1203.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::sortItems;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
5
3
[0,1,0,1,-1]
[[],[0,2],[0],[1,2],[3]]
[0,2,1,3,4]

3
1
[0,0,0]
[[1],[0],[]]
[]

3
2
[0,1,0]
[[],[0],[1]]
[]

)");

using t1203 = SolutionTests<Solution>;

TEST_P(t1203, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.sortItems(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t1203,
    t1203::parameters(kCases.size()),
    t1203::name);
