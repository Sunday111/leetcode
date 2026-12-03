#include "3884.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::firstMatchingIndex;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
"abcacbd"
1

"abc"
1

"abcdab"
-1


)");

using t3884 = SolutionTests<Solution>;

TEST_P(t3884, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.firstMatchingIndex(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t3884,
    t3884::parameters(kCases.size()),
    t3884::name);
