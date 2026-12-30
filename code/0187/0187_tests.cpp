#include <algorithm>

#include "0187.hpp"
#include "0187_2.hpp"
#include "0187_3.hpp"
#include "0187_4.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

inline static constexpr auto kMethodToTest =
    &Solution::findRepeatedDnaSequences;
inline static const auto kCases = parse_test_cases<kMethodToTest>(R"(
"AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT"
["AAAAACCCCC","CCCCCAAAAA"]

"AAAAAAAAAAAAA"
["AAAAAAAAAA"]

"A"
[]

"ACGTACGTA"
[]

"AAAAAAAAAA"
[]

"TTTTTTTTTTT"
["TTTTTTTTTT"]

"ACGTACGTACGTA"
[]

"ACGTACGTACGTACGTAC"
["ACGTACGTAC","CGTACGTACG","GTACGTACGT","TACGTACGTA"]

"GATTACAGTCCGATTACAGTC"
["GATTACAGTC"]
)");

using t0187 = SolutionTests<Solution, Solution_2, Solution_3, Solution_4>;

TEST_P(t0187, Test)
{
    run(kCases,
        [](auto& solution, auto& inputs, const auto& expected)
        {
            const auto actual =
                solution.findRepeatedDnaSequences(std::get<0>(inputs));
            EXPECT_TRUE(std::ranges::is_permutation(actual, expected));
        });
}

INSTANTIATE_TEST_SUITE_P(
    Gen,
    t0187,
    t0187::parameters(kCases.size()),
    t0187::name);
