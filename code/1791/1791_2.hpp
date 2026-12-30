
#include <vector>

#include "solution_name.hpp"

struct LC_SOLUTION_NAME(_2)
{
    int findCenter(std::vector<std::vector<int>>& e)
    {
        int a = e[0][0], b = e[0][1], c = e[1][0], d = e[1][1];
        return (a == c || b == c) ? c : d;
    }
};
