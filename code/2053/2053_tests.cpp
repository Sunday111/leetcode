#include "2053.hpp"
#include "2053_2.hpp"
#include "2053_3.hpp"
#include "2053_4.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::kthDistinct;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
["d","b","c","b","c","a"]
2
"a"

["aaa","aa","a"]
1
"aaa"

["a","b","a"]
3
""

["only"]
1
"only"

["x","x","x","y","y"]
1
""

["z","a","m","b"]
4
"b"

["a","b","a","c","d","a","e","d"]
2
"c"

["abcde","abcd","abcde","abc"]
3
""
)");

using t2053 = SolutionTests<Solution, Solution_2, Solution_3, Solution_4>;

TEST_P(t2053, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.kthDistinct(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t2053,
    t2053::parameters(kCases.size()),
    t2053::name);
