#pragma once

#include <algorithm>
#include <cctype>
#include <print>
#include <ranges>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "integral_aliases.hpp"

struct Solution
{
    u64 run(std::string_view data)
    {
        std::vector<u32> ids;

        {
            u32 n = static_cast<u32>(data.size());
            u32 i = 0;
            while (i != n)
            {
                while (i != n && !std::isdigit(data[i])) ++i;
                if (i == n) continue;
                u32 id = 0;
                while (i != n && std::isdigit(data[i]))
                {
                    (id *= 10) += (data[i] - '0') & 15;
                    ++i;
                }
                ids.push_back(id);
            }
        }

        std::unordered_map<u32, u32> id_to_freq;
        for (u32 id : ids) id_to_freq[id]++;

        std::vector<std::pair<u32, u32>> pairs;
        pairs.reserve(id_to_freq.size());
        for (auto [id, freq] : id_to_freq)
        {
            pairs.emplace_back(freq, id);
        }

        std::ranges::sort(pairs, std::greater{});

        u64 m = 1;
        for (auto [freq, id] : pairs | std::views::take(3))
        {
            m *= u64{id};
        }

        std::println("ids: {}", ids);
        return m;
    }
};
