#include "1962.hpp"
#include "1962_2.hpp"
#include "1962_3.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::minStoneSum;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
[5,4,9]
2
12
[4,3,6,7]
3
12
[1]
100000
1
[17]
3
3
[8,8,8]
2
16
[7,8]
1
11
[9,10,9,10]
3
24
[2,2,1]
100000
3
[63,64,65,127,128]
5
224
[10000,9999,5000]
4
10000
)");

using t1962 = SolutionTests<Solution, Solution_2, Solution_3>;

TEST_P(t1962, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.minStoneSum(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t1962,
    t1962::parameters(kCases.size()),
    t1962::name);
