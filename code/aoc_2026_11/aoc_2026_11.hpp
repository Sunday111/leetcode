#pragma once

#include <cassert>
#include <charconv>
#include <string_view>
#include <utility>
#include <vector>

#include "integral_aliases.hpp"
#include "namespaces.hpp"
#include "signed_integral_aliases.hpp"

struct Expr
{
    bool negate;
    i64 param;
    i64 cond_val;
    bool less;
};

inline constexpr void parse_expr(
    std::string_view line,
    std::vector<Expr>& program,
    i64& sign,
    i64& offset)
{
    line.remove_prefix(6);  // "acc = "
    const auto number = [&]
    {
        i64 value{};
        const auto end = line.data() + line.size();
        line =
            std::string_view(std::from_chars(line.data(), end, value).ptr, end);
        return value;
    };

    Expr expr{};
    expr.negate = !line.starts_with("acc");
    if (!expr.negate) line.remove_prefix(6);  // "acc + "
    expr.param = number();
    if (expr.negate) line.remove_prefix(6);  // " - acc"
    // The original accumulator equals sign * normalized_acc + offset.
    if (line.empty())
    {
        if (expr.negate) sign = -sign;
        offset = expr.negate ? expr.param - offset : offset + expr.param;
        return;
    }

    line.remove_prefix(8);  // " if acc "
    const bool less = line.front() == '<';
    line.remove_prefix(2);
    expr.less = less == (sign > 0);
    expr.cond_val = sign * (number() - offset);
    if (expr.negate) expr.param -= 2 * offset;
    expr.param *= sign;
    program.push_back(expr);
}

inline auto parse_input(std::string_view input, i64 target)
{
    std::vector<Expr> program;
    i64 sign = 1, offset = 0;
    for (auto chars : input | stdv::split('\n'))
    {
        const std::string_view line{chars};
        if (line.empty()) continue;
        parse_expr(line, program, sign, offset);
    }
    return std::pair{std::move(program), sign * (target - offset)};
}

struct SegmentTree
{
    struct Node
    {
        i64 lo{}, hi{};  // [lo, hi], relative to the parent's beginning.
        u64 count{};
        u32 inner{};  // Index of the child pair. Zero denotes a solid interval.
        bool reversed{};
    };

    Node root;
    std::vector<std::pair<Node, Node>> children;

    explicit SegmentTree(i64 value) : root{value, value, 1}, children(1) {}

    static Node translate(Node node, i64 offset)
    {
        node.lo += offset;
        node.hi += offset;
        return node;
    }

    static Node reflect(Node node, i64 axis)
    {
        std::swap(node.lo, node.hi);
        node.lo = axis - node.lo;
        node.hi = axis - node.hi;
        node.reversed = !node.reversed;
        return node;
    }

    Node join(Node left, Node right)
    {
        if (!left.count) return right;
        if (!right.count) return left;
        assert(left.hi < right.lo);
        Node parent{left.lo, right.hi, left.count + right.count};
        if (parent.count != static_cast<u64>(parent.hi - parent.lo) + 1)
        {
            parent.inner = static_cast<u32>(children.size());
            children.emplace_back(
                translate(left, -parent.lo),
                translate(right, -parent.lo));
        }
        return parent;
    }

    Node clip(Node node, i64 cut, bool keep_left)
    {
        if (!node.count) return {};
        if (node.hi < cut) return keep_left ? node : Node{};
        if (node.lo >= cut) return keep_left ? Node{} : node;
        if (!node.inner)
        {
            if (keep_left)
            {
                return {node.lo, cut - 1, static_cast<u64>(cut - node.lo)};
            }
            return {cut, node.hi, static_cast<u64>(node.hi - cut) + 1};
        }

        auto [left, right] = children[node.inner];
        if (node.reversed)
        {
            std::swap(left, right);
            left = reflect(left, node.hi);
            right = reflect(right, node.hi);
        }
        else
        {
            left = translate(left, node.lo);
            right = translate(right, node.lo);
        }
        return join(clip(left, cut, keep_left), clip(right, cut, keep_left));
    }

    void undo(const Expr& e)
    {
        const Node ran =
            e.negate ? reflect(root, e.param) : translate(root, -e.param);
        const i64 cut = e.cond_val + !e.less;
        root = e.less ? join(clip(ran, cut, true), clip(root, cut, false))
                      : join(clip(root, cut, true), clip(ran, cut, false));
    }
};

inline u64 part2(std::string_view input)
{
    const auto [program, target] = parse_input(input, 2026);
    SegmentTree tree{target};
    for (const Expr& e : program | stdv::reverse) tree.undo(e);
    return tree.root.count;
}
