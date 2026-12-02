#include <algorithm>
#include <utility>
#include <vector>

#include "integral_aliases.hpp"
#include "solution_name.hpp"
#include "topological_sort.hpp"

class LC_SOLUTION_NAME()
{
    struct Group
    {
        u16 offset;
        u16 count;
        u32 child_count;
    };

    static constexpr u32 kMaxItems = 30'000;
    static constexpr u32 kMaxGroups = 2 * kMaxItems;
    inline static Group groups[kMaxGroups];
    inline static u16 members[kMaxItems];
    inline static u16 local_indices[kMaxItems];
    inline static u16 num_local_parents[kMaxItems];
    inline static u16 item_child_count[kMaxItems];
    inline static u16 group_order[kMaxGroups];
    inline static u32 remaining_degree[kMaxGroups];

    [[gnu::always_inline,
      gnu::flatten]] static std::pair<const u16*, const u16*>
    members_of(u32 id)
    {
        const u16* first = members + groups[id].offset;
        return {first, first + groups[id].count};
    }

    [[gnu::always_inline, gnu::flatten]] static std::pair<u32*, u32*>
    parents_of(std::vector<u32>& row)
    {
        u32* first = row.data();
        return {first, first + row.size()};
    }

public:
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    std::vector<int> sortItems(
        u32 num_items,
        u32 num_groups,
        std::vector<int>& in_group,
        std::vector<std::vector<int>>& in_before_items)
    {
        // Make each item belong to some group
        for (int& group_id : in_group)
        {
            if (group_id == -1)
            {
                group_id = static_cast<int>(num_groups++);
            }
        }

        std::fill_n(groups, num_groups, Group{});
        const u32* item_to_group =
            reinterpret_cast<const u32*>(in_group.data());
        for (u32 item = 0; item != num_items; ++item)
        {
            local_indices[item] = groups[item_to_group[item]].count++;
        }

        u32 offset = 0;
        for (u32 id = 0; id != num_groups; ++id)
        {
            auto& group = groups[id];
            group.offset = offset & 0xFFFF;
            offset += group.count;
        }

        std::fill_n(item_child_count, num_items, 0u);
        auto* before_items =
            reinterpret_cast<std::vector<std::vector<u32>>&>(in_before_items)
                .data();
        for (u32 item = 0; item != num_items; ++item)
        {
            u32 group_id = item_to_group[item];
            members[groups[group_id].offset + local_indices[item]] =
                item & 0xFFFF;
            auto row = parents_of(before_items[item]);
            auto* parents = row.first;
            u32 local = 0;
            u32 end = static_cast<u32>(row.second - parents);
            while (local != end)
            {
                u32 parent = parents[local];
                u32 parent_group = item_to_group[parent];
                if (parent_group == group_id)
                {
                    ++item_child_count[parent];
                    parents[local++] = local_indices[parent];
                }
                else
                {
                    ++groups[parent_group].child_count;
                    parents[local] = parents[--end];
                    parents[end] = parent_group;
                }
            }
            num_local_parents[item] = local & 0xFFFF;
        }

        auto for_each_parent_group = [&](u32 id, auto visit)
        {
            auto range = members_of(id);
            for (auto member = range.first; member != range.second; ++member)
            {
                auto row = parents_of(before_items[*member]);
                for (auto p = row.first + num_local_parents[*member];
                     p != row.second;
                     ++p)
                {
                    visit(*p);
                }
            }
        };
        if (!topological_sort(
                num_groups,
                for_each_parent_group,
                [](u32 id) { return groups[id].child_count; },
                group_order,
                remaining_degree))
        {
            return {};
        }

        std::vector<u32> result(num_items);
        u32* out = result.data();
        for (u32 i = num_groups; i != 0; --i)
        {
            auto range = members_of(group_order[i - 1]);
            const u16* group_members = range.first;
            u32 count = static_cast<u32>(range.second - group_members);
            auto for_each_local_parent = [&](u32 local, auto visit)
            {
                u32 item = group_members[local];
                const auto* parents = parents_of(before_items[item]).first;
                for (u32 j = 0; j != num_local_parents[item]; ++j)
                {
                    visit(parents[j]);
                }
            };
            if (!topological_sort(
                    count,
                    for_each_local_parent,
                    [&](u32 local)
                    { return item_child_count[group_members[local]]; },
                    local_indices,
                    remaining_degree))
            {
                return {};
            }
            for (u32 j = count; j != 0; --j)
            {
                *out++ = group_members[local_indices[j - 1]];
            }
        }
        return std::move(reinterpret_cast<std::vector<int>&>(result));
    }
};
