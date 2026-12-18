#include "1552.hpp"
#include "1552_2.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::maxDistance;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
[1,2,3,4,7]
3
3
[5,4,3,2,1,1000000000]
2
999999999
[9,8]
2
1
[17,1,13,5,9]
5
4
[100,2,99,1]
3
1
[22,1,13,8,4,18]
4
5
[1000000000,1,500000000,500000001]
3
499999999
)");

using t1552 = SolutionTests<Solution, Solution_2>;

TEST_P(t1552, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.maxDistance(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t1552,
    t1552::parameters(kCases.size()),
    t1552::name);
