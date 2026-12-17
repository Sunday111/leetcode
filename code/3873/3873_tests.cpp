#include "3873.hpp"
#include "3873_chained_hash_map.hpp"
#include "3873_fixed_hash_map.hpp"
#include "3873_hash_map.hpp"
#include "3873_optimized.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::maxActivated;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
[[1,1],[1,2],[2,2]]
4

[[2,2],[1,1],[3,3]]
3

[[2,3],[2,2],[1,1],[4,5]]
4


)");

using t3873 = SolutionTests<
    Solution,
    Solution_hash_map,
    Solution_fixed_hash_map,
    Solution_chained_hash_map,
    Solution_optimized>;

TEST_P(t3873, Test)
{
    check(
        kCases,
        [](auto& solution, auto&... args)
        { return solution.maxActivated(args...); });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t3873,
    t3873::parameters(kCases.size()),
    t3873::name);
