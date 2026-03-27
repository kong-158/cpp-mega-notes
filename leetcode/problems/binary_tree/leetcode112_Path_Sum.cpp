// ============================================================
// 题目：路径总和 (LeetCode #112)
// 难度：Easy
// 关联课程：02_data_structures/04_trees_bst + 04_cs106B/01_recursion_fundamentals
// 核心考点：树路径、递归、前缀和思想
// ============================================================

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* left, TreeNode* right) : val(x), left(left), right(right) {}
};

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
    void collect(TreeNode* node, int sum, vector<int>& vals) {
        if (!node) return;
        sum += node->val;
        if (!node->left && !node->right) {
            vals.push_back(sum);
            return;
        }
        collect(node->left, sum, vals);
        collect(node->right, sum, vals);
    }
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        vector<int> vals;
        collect(root, 0, vals);
        for (int x : vals) if (x == targetSum) return true;
        return false;
    }
};
}

// ── 解法二：优化 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 相比暴力法，这一步开始引入额外数据结构或中间状态缓存。
// 2. 优化重点是减少重复计算，或把一次区间扫描改成可复用的信息维护。
// 3. 这一版通常还不是最优，但已经能清晰体现优化方向。

namespace Better {
class Solution {
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (!root) return false;
        queue<pair<TreeNode*, int>> q;
        q.push({root, root->val});
        while (!q.empty()) {
            auto [node, sum] = q.front(); q.pop();
            if (!node->left && !node->right && sum == targetSum) return true;
            if (node->left) q.push({node->left, sum + node->left->val});
            if (node->right) q.push({node->right, sum + node->right->val});
        }
        return false;
    }
};
}

// ── 解法三：最优解 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 先抓住题目的结构性质，例如单调性、递推关系、图连通性或有序性。
// 2. 再用最合适的数据结构/算法模型把核心操作压到最低复杂度。
// 3. 写代码时重点关注边界条件、状态定义和每一步转移为什么成立。

namespace Optimal {
class Solution {
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (!root) return false;
        if (!root->left && !root->right) return root->val == targetSum;
        return hasPathSum(root->left, targetSum - root->val) || hasPathSum(root->right, targetSum - root->val);
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：02_data_structures/04_trees_bst + 04_cs106B/01_recursion_fundamentals；树路径、递归、前缀和思想。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
