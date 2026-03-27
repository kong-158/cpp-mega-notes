// ============================================================
// 题目：全排列 (LeetCode #46)
// 难度：Medium
// 关联课程：04_cs106B/02_recursion_advanced + implementations/algorithms/backtracking.cpp
// 核心考点：回溯、状态选择、排列生成
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> ans;
        do { ans.push_back(nums); } while (next_permutation(nums.begin(), nums.end()));
        return ans;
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
    vector<vector<int>> ans;
    void dfs(vector<int>& nums, vector<int>& path, vector<int>& used) {
        if (path.size() == nums.size()) {
            ans.push_back(path);
            return;
        }
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            if (used[i]) continue;
            used[i] = 1;
            path.push_back(nums[i]);
            dfs(nums, path, used);
            path.pop_back();
            used[i] = 0;
        }
    }
public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<int> path, used(nums.size(), 0);
        dfs(nums, path, used);
        return ans;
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
    vector<vector<int>> result;
    void backtrack(vector<int>& nums, int first) {
        if (first == static_cast<int>(nums.size())) {
            result.push_back(nums);
            return;
        }
        for (int i = first; i < static_cast<int>(nums.size()); ++i) {
            swap(nums[first], nums[i]);
            backtrack(nums, first + 1);
            swap(nums[first], nums[i]);
        }
    }
public:
    vector<vector<int>> permute(vector<int>& nums) {
        backtrack(nums, 0);
        return result;
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：04_cs106B/02_recursion_advanced + implementations/algorithms/backtracking.cpp；回溯、状态选择、排列生成。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
