#pragma once  // IWYU pragma: always_keep

#ifndef LC_LOCAL_BUILD

#include <iostream>

inline auto init = []
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
    return 'c';
}();
#endif
