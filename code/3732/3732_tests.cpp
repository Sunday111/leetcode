#include "3732.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::maxProduct;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
[-5,7,0]
3500000

[-4,-2,-1,-3]
1200000

[0,10,0]
0


)");

using t3732 = SolutionTests<Solution>;

TEST_P(t3732, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.maxProduct(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t3732,
    t3732::parameters(kCases.size()),
    t3732::name);
