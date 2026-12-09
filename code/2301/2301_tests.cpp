#include "2301.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::matchReplacement;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
"fool3e7bar"
"leet"
[["e","3"],["t","7"],["t","8"]]
true

"fooleetbar"
"f00l"
[["o","0"]]
false

"Fool33tbaR"
"leetd"
[["e","3"],["t","7"],["t","8"],["d","b"],["p","b"]]
true
)");

using t2301 = SolutionTests<Solution>;

TEST_P(t2301, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.matchReplacement(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t2301,
    t2301::parameters(kCases.size()),
    t2301::name);
