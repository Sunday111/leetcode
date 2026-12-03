#include "aoc_2026_03.hpp"
#include "input.hpp"
#include "solution_tests.hpp"
#include "test_cases_helpers.hpp"

static const auto main_cases = parse_test_cases_with_types<
    std::tuple<std::string_view>,
    std::tuple<u32, u32>>(main_input_cases);

template <auto solve, u32 answer_index>
static auto cases_with_main(std::string_view examples)
{
    auto cases = parse_test_cases<solve>(examples);
    for (const auto& [inputs, answers] : main_cases)
    {
        cases.emplace_back(inputs, std::get<answer_index>(answers));
    }
    return cases;
}

static const auto part_1_cases =
    cases_with_main<+part1, 0>(part_1_example_cases);

using taoc_2026_03_part1 = SolutionTests<decltype(part1)>;
TEST_P(taoc_2026_03_part1, Test)
{
    check(part_1_cases, &decltype(part1)::operator());
}
INSTANTIATE_TEST_SUITE_P(
    Gen,
    taoc_2026_03_part1,
    taoc_2026_03_part1::parameters(part_1_cases.size()),
    taoc_2026_03_part1::name);

static const auto part_2_cases =
    cases_with_main<+part2, 1>(part_2_example_cases);

using taoc_2026_03_part2 = SolutionTests<decltype(part2)>;
TEST_P(taoc_2026_03_part2, Test)
{
    check(part_2_cases, &decltype(part2)::operator());
}
INSTANTIATE_TEST_SUITE_P(
    Gen,
    taoc_2026_03_part2,
    taoc_2026_03_part2::parameters(part_2_cases.size()),
    taoc_2026_03_part2::name);
