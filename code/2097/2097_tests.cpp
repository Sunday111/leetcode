#include <algorithm>
#include <tuple>

#include "2097.hpp"
#include "2097_linked.hpp"
#include "2097_skylake.hpp"
#include "integral_aliases.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest = &Solution::validArrangement;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
[[0,1000000000]]
[[0,1000000000]]

[[5,1],[4,5],[11,9],[9,4]]
[[11,9],[9,4],[4,5],[5,1]]

[[8,2],[6,8],[2,6]]
[[8,2],[2,6],[6,8]]

[[1,2],[2,1],[1,3]]
[[1,2],[2,1],[1,3]]

[[1,2],[1,3],[2,1],[3,1],[1,4]]
[[1,2],[2,1],[1,3],[3,1],[1,4]]
)");

using t2097 = SolutionTests<Solution, Solution_linked, Solution_skylake>;

TEST_P(t2097, Test)
{
    run(kCases,
        [](auto& solution, auto& inputs, const auto& expected)
        {
            const auto trail = solution.validArrangement(std::get<0>(inputs));
            ASSERT_TRUE(std::ranges::is_permutation(trail, expected));
            for (u32 i = 1; i != trail.size(); ++i)
            {
                EXPECT_EQ(trail[i - 1][1], trail[i][0]);
            }
        });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t2097,
    t2097::parameters(kCases.size()),
    t2097::name);
