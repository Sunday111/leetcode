#pragma once

#ifdef LC_LOCAL_BUILD

struct TreeNode
{
    int val;
    TreeNode* left;
    TreeNode* right;
    [[gnu::always_inline]] TreeNode() : val(0), left(nullptr), right(nullptr) {}
    [[gnu::always_inline]] explicit TreeNode(int x)
        : val(x),
          left(nullptr),
          right(nullptr)
    {
    }
    [[gnu::always_inline]] TreeNode(int x, TreeNode* left, TreeNode* right)
        : val(x),
          left(left),
          right(right)
    {
    }
};

#endif
