// ============================================================
// 题目：三数之和 (LeetCode #15)
// 难度：Medium
// 关联课程：02_data_structures/02_arrays_linked_lists + 04_cs106B/03_sorting_searching
// 核心考点：排序、双指针、去重
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> ans;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            for (int j = i + 1; j < static_cast<int>(nums.size()); ++j) {
                for (int k = j + 1; k < static_cast<int>(nums.size()); ++k) {
                    if (nums[i] + nums[j] + nums[k] == 0) ans.push_back({nums[i], nums[j], nums[k]});
                }
            }
        }
        sort(ans.begin(), ans.end());
        ans.erase(unique(ans.begin(), ans.end()), ans.end());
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
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> ans;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            unordered_set<int> seen;
            for (int j = i + 1; j < static_cast<int>(nums.size()); ++j) {
                int need = -nums[i] - nums[j];
                if (seen.count(need)) ans.push_back({nums[i], need, nums[j]});
                seen.insert(nums[j]);
            }
        }
        for (auto& v : ans) sort(v.begin(), v.end());
        sort(ans.begin(), ans.end());
        ans.erase(unique(ans.begin(), ans.end()), ans.end());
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
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> ans;
        int n = static_cast<int>(nums.size());
        for (int i = 0; i < n; ++i) {
            if (nums[i] > 0) break;
            if (i > 0 && nums[i] == nums[i - 1]) continue;
            int left = i + 1, right = n - 1;
            while (left < right) {
                int sum = nums[i] + nums[left] + nums[right];
                if (sum == 0) {
                    ans.push_back({nums[i], nums[left], nums[right]});
                    ++left; --right;
                    while (left < right && nums[left] == nums[left - 1]) ++left;
                    while (left < right && nums[right] == nums[right + 1]) --right;
                } else if (sum < 0) {
                    ++left;
                } else {
                    --right;
                }
            }
        }
        return ans;
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：02_data_structures/02_arrays_linked_lists + 04_cs106B/03_sorting_searching；排序、双指针、去重。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
