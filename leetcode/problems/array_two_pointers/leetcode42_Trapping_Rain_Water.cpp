// ============================================================
// 题目：接雨水 (LeetCode #42)
// 难度：Hard
// 关联课程：02_data_structures/02_arrays_linked_lists + 02_data_structures/03_stack_queue
// 核心考点：前后缀最大值、双指针、单调结构思想
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
public:
    int trap(vector<int>& height) {
        int n = static_cast<int>(height.size());
        int water = 0;
        for (int i = 0; i < n; ++i) {
            int left_max = 0, right_max = 0;
            for (int l = 0; l <= i; ++l) left_max = max(left_max, height[l]);
            for (int r = i; r < n; ++r) right_max = max(right_max, height[r]);
            water += min(left_max, right_max) - height[i];
        }
        return water;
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
    int trap(vector<int>& height) {
        int n = static_cast<int>(height.size());
        if (n == 0) return 0;
        vector<int> left_max(n), right_max(n);
        left_max[0] = height[0];
        for (int i = 1; i < n; ++i) left_max[i] = max(left_max[i - 1], height[i]);
        right_max[n - 1] = height[n - 1];
        for (int i = n - 2; i >= 0; --i) right_max[i] = max(right_max[i + 1], height[i]);
        int water = 0;
        for (int i = 0; i < n; ++i) water += min(left_max[i], right_max[i]) - height[i];
        return water;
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
    int trap(vector<int>& height) {
        int left = 0, right = static_cast<int>(height.size()) - 1;
        int left_max = 0, right_max = 0, water = 0;
        while (left < right) {
            if (height[left] < height[right]) {
                left_max = max(left_max, height[left]);
                water += left_max - height[left];
                ++left;
            } else {
                right_max = max(right_max, height[right]);
                water += right_max - height[right];
                --right;
            }
        }
        return water;
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：02_data_structures/02_arrays_linked_lists + 02_data_structures/03_stack_queue；前后缀最大值、双指针、单调结构思想。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
