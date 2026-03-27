// ============================================================
// 题目：由前序与中序构造二叉树 (LeetCode #105)
// 难度：Medium
// 关联课程：02_data_structures/04_trees_bst + 04_cs106B/07_algorithm_design
// 核心考点：递归建树、哈希定位、分治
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
    TreeNode* build(vector<int>& preorder, int pl, int pr, vector<int>& inorder, int il, int ir) {
        if (pl > pr || il > ir) return nullptr;
        TreeNode* root = new TreeNode(preorder[pl]);
        int k = il;
        while (k <= ir && inorder[k] != preorder[pl]) ++k;
        int left_size = k - il;
        root->left = build(preorder, pl + 1, pl + left_size, inorder, il, k - 1);
        root->right = build(preorder, pl + left_size + 1, pr, inorder, k + 1, ir);
        return root;
    }
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        if (preorder.empty()) return nullptr;
        return build(preorder, 0, static_cast<int>(preorder.size()) - 1, inorder, 0, static_cast<int>(inorder.size()) - 1);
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
    unordered_map<int, int> pos;
    TreeNode* build(vector<int>& preorder, int& idx, int left, int right) {
        if (left > right) return nullptr;
        int root_val = preorder[idx++];
        TreeNode* root = new TreeNode(root_val);
        int mid = pos[root_val];
        root->left = build(preorder, idx, left, mid - 1);
        root->right = build(preorder, idx, mid + 1, right);
        return root;
    }
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        for (int i = 0; i < static_cast<int>(inorder.size()); ++i) pos[inorder[i]] = i;
        int idx = 0;
        return build(preorder, idx, 0, static_cast<int>(inorder.size()) - 1);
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
    unordered_map<int, int> inorder_index;
    TreeNode* buildSubtree(const vector<int>& preorder, int preorder_left, int preorder_right,
                           int inorder_left, int inorder_right) {
        if (preorder_left > preorder_right) return nullptr;
        int root_value = preorder[preorder_left];
        TreeNode* root = new TreeNode(root_value);
        int pivot = inorder_index[root_value];
        int left_size = pivot - inorder_left;
        root->left = buildSubtree(preorder, preorder_left + 1, preorder_left + left_size,
                                  inorder_left, pivot - 1);
        root->right = buildSubtree(preorder, preorder_left + left_size + 1, preorder_right,
                                   pivot + 1, inorder_right);
        return root;
    }
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        for (int i = 0; i < static_cast<int>(inorder.size()); ++i) inorder_index[inorder[i]] = i;
        return buildSubtree(preorder, 0, static_cast<int>(preorder.size()) - 1, 0, static_cast<int>(inorder.size()) - 1);
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：02_data_structures/04_trees_bst + 04_cs106B/07_algorithm_design；递归建树、哈希定位、分治。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
