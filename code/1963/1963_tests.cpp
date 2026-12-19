#include "1963.hpp"
#include "1963_2.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::minSwaps;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
"][]["
1
"]]][[["
2
"[]"
0
"]["
1
"[[][]][]"
0
"]][["
1
"]][[]][["
1
"[]]]][[[]["
2
"]]]][[[["
2
"]]]]][[[[["
3
)");

using t1963 = SolutionTests<Solution, Solution_2>;

TEST_P(t1963, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.minSwaps(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t1963,
    t1963::parameters(kCases.size()),
    t1963::name);
