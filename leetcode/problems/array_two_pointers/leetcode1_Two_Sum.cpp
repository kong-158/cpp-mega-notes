// ============================================================
// 题目：两数之和 (LeetCode #1)
// 难度：Easy
// 关联课程：02_data_structures/02_arrays_linked_lists + 02_data_structures/07_hash_tables
// 核心考点：数组遍历、哈希表查找、空间换时间
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            for (int j = i + 1; j < static_cast<int>(nums.size()); ++j) {
                if (nums[i] + nums[j] == target) return {i, j};
            }
        }
        return {};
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
    vector<int> twoSum(vector<int>& nums, int target) {
        vector<pair<int, int>> arr;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) arr.push_back({nums[i], i});
        sort(arr.begin(), arr.end());
        int left = 0, right = static_cast<int>(arr.size()) - 1;
        while (left < right) {
            long long sum = static_cast<long long>(arr[left].first) + arr[right].first;
            if (sum == target) return {arr[left].second, arr[right].second};
            if (sum < target) ++left;
            else --right;
        }
        return {};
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
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> index_of;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            int need = target - nums[i];
            if (index_of.count(need)) return {index_of[need], i};
            index_of[nums[i]] = i;
        }
        return {};
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：02_data_structures/02_arrays_linked_lists + 02_data_structures/07_hash_tables；数组遍历、哈希表查找、空间换时间。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
