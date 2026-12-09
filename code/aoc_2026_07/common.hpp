#pragma once

#include <cassert>
#include <cctype>
#include <charconv>
#include <cmath>
#include <concepts>
#include <deque>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <system_error>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

#include "integral_aliases.hpp"
#include "math/matrix/mat_add.hpp"
#include "math/matrix/mat_cast.hpp"
#include "math/matrix/mat_sub.hpp"
#include "math/matrix/matrix.hpp"
#include "signed_integral_aliases.hpp"
#include "tagged_id.hpp"

using Vec2i = Mat<i32, 2, 1>;

using NodeId = TaggedID<struct NodeTag, u32>;

constexpr bool is_zero(std::floating_point auto value) noexcept
{
    return std::fpclassify(value) == FP_ZERO;
}

struct NameRegistry
{
    std::deque<std::string> names;
    std::unordered_map<std::string_view, NodeId> ids;

    NameRegistry() = default;
    NameRegistry(const NameRegistry&) = delete;
    NameRegistry& operator=(const NameRegistry&) = delete;

    NodeId intern(std::string_view name)
    {
        if (auto it = ids.find(name); it != ids.end()) return it->second;
        const auto id = NodeId::FromValue(static_cast<u32>(names.size()));
        ids.emplace(names.emplace_back(name), id);
        return id;
    }
};

using InstrBetween = std::tuple<NodeId, NodeId, NodeId>;
using InstrOffset = std::tuple<NodeId, NodeId, Vec2i>;

struct ParsedInput
{
    std::vector<std::pair<NodeId, Vec2i>> anchors;
    std::vector<InstrBetween> between;
    std::vector<InstrOffset> offsets;
};

inline static constexpr auto parse_line =
    [](std::string_view s, NameRegistry& registry, ParsedInput& parsed)
{
    auto skip_space = [&]()
    {
        while (!s.empty() && std::isspace(s[0])) s.remove_prefix(1);
    };

    skip_space();
    if (s.empty()) return;

    auto read_name = [&]() -> std::optional<std::string_view>
    {
        size_t i = 0, n = s.size();
        if (n == 0 || !std::isalpha(s[0])) return std::nullopt;
        while (i != n && !std::isspace(s[i])) ++i;
        auto name = s.substr(0, i);
        s.remove_prefix(i);
        return name;
    };

    const auto name = read_name();
    if (!name) return;
    skip_space();
    if (!s.starts_with("is")) return;
    s.remove_prefix(2);
    skip_space();

    auto read_int = [&]() -> std::optional<i32>
    {
        if (s.starts_with('+')) s.remove_prefix(1);
        i32 value{};
        const auto [end, ec] =
            std::from_chars(s.data(), s.data() + s.size(), value);
        if (ec != std::errc{}) return std::nullopt;
        s.remove_prefix(
            static_cast<std::string_view::size_type>(end - s.data()));
        return value;
    };

    auto read_coords = [&]() -> std::optional<Vec2i>
    {
        return read_int().and_then(
            [&](i32 x) -> std::optional<Vec2i>
            {
                if (!s.starts_with(',')) return std::nullopt;
                s.remove_prefix(1);
                if (auto opt = read_int())
                {
                    return Vec2i{x, *opt};
                }
                return std::nullopt;
            });
    };

    if (s.starts_with("at"))
    {
        s.remove_prefix(2);
        skip_space();
        if (auto pos = read_coords())
        {
            parsed.anchors.emplace_back(registry.intern(*name), *pos);
        }
        return;
    }
    if (s.starts_with("between"))
    {
        s.remove_prefix(7);
        skip_space();
        const auto a = read_name();
        if (!a) return;
        skip_space();
        if (!s.starts_with("and")) return;
        s.remove_prefix(3);
        skip_space();
        if (auto b = read_name())
        {
            parsed.between.push_back(
                {registry.intern(*name),
                 registry.intern(*a),
                 registry.intern(*b)});
        }
        return;
    }
    const auto offset = read_coords();
    if (!offset) return;
    skip_space();
    if (!s.starts_with("from")) return;
    s.remove_prefix(4);
    skip_space();
    if (auto from = read_name())
    {
        parsed.offsets.push_back(
            {registry.intern(*name), registry.intern(*from), *offset});
    }
};

inline static constexpr auto parse_input =
    [](std::string_view input, NameRegistry& registry)
{
    ParsedInput parsed;
    for (auto line : input | std::views::split('\n'))
    {
        parse_line(std::string_view{line}, registry, parsed);
    }
    return parsed;
};

// delta is the offset from parent to point.
class OffsetGroups
{
public:
    explicit OffsetGroups(u32 n)
    {
        groups.reserve(n);
        for (u32 i = 0; i != n; ++i)
        {
            groups.push_back({NodeId::FromValue(i), {}, 1});
        }
    }

    u32 size() const { return static_cast<u32>(groups.size()); }

    std::tuple<NodeId, Vec2i> find(NodeId id)
    {
        auto& node = group(id);
        if (group(node.parent).parent != node.parent)
        {
            const auto [root, delta] = find(node.parent);
            node.parent = root;
            node.delta = node.delta + delta;
        }
        return {node.parent, node.delta};
    }

    // Called before merging offsets. A later anchor overwrites the earlier one.
    void anchor(NodeId id, NodeId origin, Vec2i position)
    {
        auto& node = group(id);
        if (node.parent == id) ++group(origin).size;
        node.parent = origin;
        node.delta = position;
    }

    // Enforce to = from + delta.
    void merge(NodeId to, NodeId from, Vec2i delta)
    {
        auto [a, to_delta] = find(to);
        auto [b, from_delta] = find(from);
        if (a == b)
        {
            assert(to_delta == from_delta + delta);
            return;
        }
        delta = from_delta + delta - to_delta;
        if (group(a).size > group(b).size)
        {
            std::swap(a, b);
            delta = Vec2i{} - delta;
        }
        auto& child = group(a);
        auto& parent = group(b);
        child.parent = b;
        child.delta = delta;
        parent.size += child.size;
    }

private:
    struct Group
    {
        NodeId parent;
        Vec2i delta;
        u32 size;
    };

    std::vector<Group> groups;

    Group& group(NodeId id) { return groups[id.GetValue()]; }
};

// For group roots M, A and B, a midpoint rule gives 2M - A - B = bias.
template <typename T>
inline auto midpoint_equation(OffsetGroups& alias, const InstrBetween& rule)
{
    const auto& [mid, a, b] = rule;
    const auto [m, dm] = alias.find(mid);
    const auto [x, dx] = alias.find(a);
    const auto [y, dy] = alias.find(b);
    return std::tuple{
        m,
        x,
        y,
        mat_cast<T>(dx) + mat_cast<T>(dy) - mat_cast<T>(dm) * 2};
}

inline Vec2i
solve_coordinates(std::string_view input, std::string_view target, auto solve)
{
    NameRegistry registry;
    auto [anchors, between, offsets] = parse_input(input, registry);
    const auto target_it = registry.ids.find(target);
    assert(target_it != registry.ids.end());
    const NodeId target_id = target_it->second;
    const auto origin =
        NodeId::FromValue(static_cast<u32>(registry.names.size()));
    OffsetGroups alias(origin.GetValue() + 1);
    for (const auto& [id, pos] : anchors) alias.anchor(id, origin, pos);
    for (const auto& [to, from, delta] : offsets)
    {
        alias.merge(to, from, delta);
    }

    const auto [target_root, target_delta] = alias.find(target_id);
    const auto [origin_root, origin_delta] = alias.find(origin);
    const auto delta = target_delta - origin_delta;
    if (target_root == origin_root) return delta;

    return solve(alias, between, target_root, origin_root, delta);
}
