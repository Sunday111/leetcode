#include "1844.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::replaceDigits;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
"a1c1e1"        "abcdef"
"a1b2c3d4e"     "abbdcfdhe"
)");

using t1844 = SolutionTests<Solution>;

TEST_P(t1844, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.replaceDigits(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t1844,
    t1844::parameters(kCases.size()),
    t1844::name);
