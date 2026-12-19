#include "1964.hpp"
#include "1964_2.hpp"
#include "1964_3.hpp"
#include "1964_4.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest =
    &Solution::longestObstacleCourseAtEachPosition;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
[1,2,3,2]
[1,2,3,3]
[2,2,1]
[1,2,1]
[3,1,5,6,4,2]
[1,1,2,3,2,2]
[1]
[1]
[7,7,7,7,7]
[1,2,3,4,5]
[5,4,3,2,1]
[1,1,1,1,1]
[1,3,2,2,4,3,3,5]
[1,2,2,3,4,4,5,6]
[4096,4095,4096,4097,4095,4096]
[1,1,2,3,2,3]
[10000000,1,10000000,1,10000000]
[1,1,2,2,3]
)");

using t1964 = SolutionTests<Solution, Solution_2, Solution_3, Solution_4>;

TEST_P(t1964, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.longestObstacleCourseAtEachPosition(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t1964,
    t1964::parameters(kCases.size()),
    t1964::name);
