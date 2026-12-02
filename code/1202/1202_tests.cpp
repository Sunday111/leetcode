#include "1202.hpp"
#include "1202_2.hpp"
#include "1202_3.hpp"
#include "1202_4.hpp"
#include "1202_5.hpp"
#include "1202_6.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::smallestStringWithSwaps;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
"dcab"
[[0,3],[1,2]]
"bacd"

"dcab"
[[0,3],[1,2],[0,2]]
"abcd"

"cba"
[[0,1],[1,2]]
"abc"

"z"
[]
"z"

"cba"
[]
"cba"

"gfedcba"
[[0,2],[2,4],[1,5],[4,0]]
"cbedgfa"

"zazaba"
[[5,4],[3,2],[1,0],[4,3],[2,1]]
"aaabzz"

"zyx"
[[1,1],[2,0],[0,2],[2,0]]
"xyz"

"zyzyxyxyvwvwtwtwu"
[[16,14],[15,13],[14,12],[13,11],[12,10],[11,9],[10,8],[9,7],[8,6],[7,5],[6,4],[5,3],[4,2],[3,1],[2,0]]
"twtwuwvwvyxyxyzyz"
)");

using t1202 = SolutionTests<
    Solution,
    Solution_2,
    Solution_3,
    Solution_4,
    Solution_5,
    Solution_6>;

TEST_P(t1202, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.smallestStringWithSwaps(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t1202,
    t1202::parameters(kCases.size()),
    t1202::name);
