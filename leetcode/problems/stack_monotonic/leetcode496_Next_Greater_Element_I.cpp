// ============================================================
// 题目：下一个更大元素 (LeetCode #496)
// 难度：Easy
// 关联课程：02_data_structures/03_stack_queue + 02_data_structures/07_hash_tables
// 核心考点：单调栈、映射、数组扫描
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        vector<int> ans;
        for (int x : nums1) {
            int pos = 0;
            while (nums2[pos] != x) ++pos;
            int next = -1;
            for (int i = pos + 1; i < static_cast<int>(nums2.size()); ++i) {
                if (nums2[i] > x) { next = nums2[i]; break; }
            }
            ans.push_back(next);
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
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int, int> next_greater;
        for (int i = 0; i < static_cast<int>(nums2.size()); ++i) {
            int next = -1;
            for (int j = i + 1; j < static_cast<int>(nums2.size()); ++j) {
                if (nums2[j] > nums2[i]) { next = nums2[j]; break; }
            }
            next_greater[nums2[i]] = next;
        }
        vector<int> ans;
        for (int x : nums1) ans.push_back(next_greater[x]);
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
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int, int> next_greater;
        stack<int> st;
        for (int x : nums2) {
            while (!st.empty() && x > st.top()) {
                next_greater[st.top()] = x;
                st.pop();
            }
            st.push(x);
        }
        while (!st.empty()) {
            next_greater[st.top()] = -1;
            st.pop();
        }
        vector<int> ans;
        for (int x : nums1) ans.push_back(next_greater[x]);
        return ans;
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：02_data_structures/03_stack_queue + 02_data_structures/07_hash_tables；单调栈、映射、数组扫描。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
