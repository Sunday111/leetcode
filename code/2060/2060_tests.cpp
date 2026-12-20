#include "2060.hpp"
#include "2060_3.hpp"
#include "2060_4.hpp"
#include "2060_5.hpp"
#include "2060_dp.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::possiblyEquals;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
"internationalization"
"i18n"
true

"l123e"
"44"
true

"a5b"
"c5b"
false
)");

using t2060 =
    SolutionTests<Solution, Solution_dp, Solution_3, Solution_4, Solution_5>;

TEST_P(t2060, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.possiblyEquals(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t2060,
    t2060::parameters(kCases.size()),
    t2060::name);
