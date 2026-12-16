#include <vector>

#include "integral_aliases.hpp"
#include "minmax/upd_max.hpp"
#include "solution_name.hpp"

class LC_SOLUTION_NAME()
{
public:
    inline static u32 l[100'000];
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u32 longestArithmetic(const std::vector<int>& nums) noexcept
    {
        l[0] = 1, l[1] = 2;
        const auto a = reinterpret_cast<const u32*>(nums.data());
        const u32 n = nums.size() & ~u32{};
        u32 pd = a[1] - a[0], r = 3;
        for (u32 i = 2; i != n; ++i)
        {
            const u32 d = a[i] - a[i - 1];
            l[i] = d == pd ? l[i - 1] + 1 : 2;
            pd = d;
            if (l[i] == 2 && i > 2)
            {
                u32 k = i - 2;
                u32 dk = a[k] - a[k - 1];
                if (a[k] + 2 * dk == a[i])
                {
                    upd_max(r, l[k] + 2);
                }
            }
            upd_max(r, l[i]);
            upd_max(r, l[i - 1] + 1);
            if (l[i] > i) continue;
            const u32 j = i - l[i];
            upd_max(r, l[i] + 1);
            if (!j) continue;
            u32 k = j - 1;
            if (a[k] + 2 * d != a[j + 1]) continue;

            upd_max(r, l[i] + 2);

            if (k && d + a[k - 1] == a[k]) upd_max(r, l[k] + l[i] + 1);
        }

        return r;
    }
};
