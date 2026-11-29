#include "2076.hpp"
#include "2076_2.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::friendRequests;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
3
[[0,1]]
[[0,2],[2,1]]
[true,false]

3
[[0,1]]
[[1,2],[0,2]]
[true,false]

5
[[0,1],[1,2],[2,3]]
[[0,4],[1,2],[3,1],[3,4]]
[true,false,true,false]

6
[[0,5]]
[[1,2],[3,4],[0,1],[5,3],[2,4],[4,2],[0,2],[3,5]]
[true,true,true,true,false,false,true,true]

1000
[[63,999],[64,128]]
[[0,63],[1,999],[0,1],[128,127],[127,64],[999,128],[64,63],[0,64]]
[true,true,false,true,false,true,true,true]
)");

using t2076 = SolutionTests<Solution, Solution_2>;

TEST_P(t2076, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.friendRequests(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t2076,
    t2076::parameters(kCases.size()),
    t2076::name);
