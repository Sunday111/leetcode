#include <cctype>
#include <cstdio>
#include <string>

#include "aoc_2026_03.hpp"

int main()
{
    std::string grid;
    char buffer[4096];
    while (auto count = std::fread(buffer, 1, sizeof(buffer), stdin))
    {
        grid.append(buffer, count);
    }
    if (std::ferror(stdin)) return 1;
    while (!grid.empty() && std::isspace(static_cast<unsigned char>(grid.back())))
    {
        grid.pop_back();
    }
    return static_cast<int>(part2(grid));
}
