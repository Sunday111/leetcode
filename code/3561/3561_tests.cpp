#include "3561_avx2.hpp"
#include "3561_branched_in_place.hpp"
#include "3561_branchless.hpp"
#include "3561_simple.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest =
    &Solution_branchless::resultingString;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
"abc"
"c"

"adcb"
""

"zadb"
"db"

"acacacacacacacacacacacacacacacmazn"
"acacacacacacacacacacacacacacac"

)");

using t3561 = SolutionTests<
    Solution_branchless,
    Solution_avx2,
    Solution_branched_in_place,
    Solution_simple>;

TEST_P(t3561, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.resultingString(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t3561,
    t3561::parameters(kCases.size()),
    t3561::name);
