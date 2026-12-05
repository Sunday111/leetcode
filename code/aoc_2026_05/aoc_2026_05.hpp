#include <charconv>
#include <stdexcept>
#include <string_view>
#include <system_error>
#include <vector>

#include "bitsets/bitset_view/bsv_required_buffer_words.hpp"
#include "bitsets/bitset_view/bsv_set.hpp"
#include "integral_aliases.hpp"

enum class CommandType : u8
{
    Append,
    Mul,
    Div,
    Replace,
    Oct,
    Backspace
};

struct Command
{
    CommandType type = CommandType::Append;
    u32 arg1{}, arg2{};

    constexpr u32 operator()(u32 value) const
    {
        using enum CommandType;
        switch (type)
        {
        case Append:
            return value * 10 + arg1;
        case Mul:
            return value * arg1;
        case Div:
            return value / arg1;
        case Backspace:
            return value / 10;
        case Replace:
        case Oct:
        {
            u32 base = type == Oct ? 8u : 10u;
            u32 result = 0, place = 1;
            do
            {
                u32 digit = value % base;
                if (type == Replace && digit == arg1) digit = arg2;
                result += digit * place;
                place *= 10;
                value /= base;
            } while (value);
            return result;
        }
        }
        throw std::invalid_argument("unknown command type");
    }
};

inline static constexpr auto parse_commands =
    [](std::string_view input) -> std::vector<Command>
{
    using enum CommandType;
    auto digit = [](char c) -> u32
    {
        if (c < '0' || c > '9') throw std::invalid_argument("expected a digit");
        return c & 15;
    };

    auto parse_button = [digit](std::string_view button) -> Command
    {
        if (button == "oct") return {Oct};
        if (button == "bksp") return {Backspace};
        if (button.size() == 1) return {Append, digit(button.front())};
        if (button.size() == 4 && button.substr(1, 2) == "->")
        {
            return {Replace, digit(button.front()), digit(button.back())};
        }
        if (button.starts_with('*') || button.starts_with('/'))
        {
            auto type = button.front() == '*' ? Mul : Div;
            button.remove_prefix(1);
            u32 operand{};
            auto end = button.data() + button.size();
            auto [ptr, ec] = std::from_chars(button.data(), end, operand);
            if (ec != std::errc{} || ptr != end ||
                (type == Div && operand == 0))
            {
                throw std::invalid_argument("invalid arithmetic operand");
            }
            return {type, operand};
        }
        throw std::invalid_argument("unknown button");
    };

    std::vector<Command> commands;
    while (!input.empty())
    {
        auto start = input.find_first_not_of(" \t\r\n");
        if (start == input.npos) break;
        input.remove_prefix(start);
        auto end = input.find(']');
        if (input.front() != '[' || end == input.npos)
        {
            throw std::invalid_argument("expected a bracketed button");
        }
        commands.push_back(parse_button(input.substr(1, end - 1)));
        input.remove_prefix(end + 1);
    }
    return commands;
};

inline static constexpr auto part1 = [](std::string_view input)
{
    auto commands = parse_commands(input);

    constexpr u32 capacity = 1'000;
    u32 words[bsv_required_buffer_words<u32>(capacity)]{};
    BitsetView<u32, capacity> seen{words};
    u32 s = 0;

    [&](this auto&& dfs, u32 x, u32 i) -> void
    {
        if (i++ == 3)
        {
            s += x & -u32{bsv_set<true>(seen, x).changed};
            return;
        }

        for (auto& cmd : commands) dfs(cmd(x), i);
    }(0, 0);

    return s;
};

inline static constexpr auto part2 = [](std::string_view input)
{
    const auto commands = parse_commands(input);

    constexpr u32 capacity = 10'000;
    u32 words[bsv_required_buffer_words<u32>(capacity)]{};
    BitsetView<u32, capacity> seen{words};
    u32 q[capacity], qs = 1, s = 0;

    q[0] = 0;
    bsv_set<true>(seen, 0);

    while (qs)
    {
        u32 x = q[--qs];
        for (auto& cmd : commands)
        {
            u32 v = cmd(x);
            if (v >= capacity) continue;
            bool is_new = bsv_set<true>(seen, v).changed;
            q[qs] = v;
            qs += is_new;
            s += v & -u32{is_new};
        }
    }

    return s;
};
