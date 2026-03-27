// ============================================================
// 题目：柱状图中最大的矩形 (LeetCode #84)
// 难度：Hard
// 关联课程：02_data_structures/03_stack_queue + 04_cs106B/07_algorithm_design
// 核心考点：单调栈、边界扩展、面积计算
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = static_cast<int>(heights.size());
        int ans = 0;
        for (int i = 0; i < n; ++i) {
            int min_h = INT_MAX;
            for (int j = i; j < n; ++j) {
                min_h = min(min_h, heights[j]);
                ans = max(ans, min_h * (j - i + 1));
            }
        }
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
    int largestRectangleArea(vector<int>& heights) {
        int n = static_cast<int>(heights.size());
        int ans = 0;
        for (int i = 0; i < n; ++i) {
            int left = i, right = i;
            while (left - 1 >= 0 && heights[left - 1] >= heights[i]) --left;
            while (right + 1 < n && heights[right + 1] >= heights[i]) ++right;
            ans = max(ans, heights[i] * (right - left + 1));
        }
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
    int largestRectangleArea(vector<int>& heights) {
        vector<int> h = heights;
        h.push_back(0);
        stack<int> st;
        int ans = 0;
        for (int i = 0; i < static_cast<int>(h.size()); ++i) {
            while (!st.empty() && h[i] < h[st.top()]) {
                int height = h[st.top()]; st.pop();
                int left = st.empty() ? -1 : st.top();
                int width = i - left - 1;
                ans = max(ans, height * width);
            }
            st.push(i);
        }
        return ans;
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：02_data_structures/03_stack_queue + 04_cs106B/07_algorithm_design；单调栈、边界扩展、面积计算。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
