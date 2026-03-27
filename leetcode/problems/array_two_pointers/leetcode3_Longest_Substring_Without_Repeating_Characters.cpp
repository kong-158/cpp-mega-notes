// ============================================================
// 题目：最长无重复子串 (LeetCode #3)
// 难度：Medium
// 关联课程：01_cpp_basics/03_arrays_strings + 02_data_structures/07_hash_tables
// 核心考点：滑动窗口、哈希计数、双指针
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int ans = 0;
        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            vector<int> freq(256, 0);
            for (int j = i; j < static_cast<int>(s.size()); ++j) {
                if (++freq[static_cast<unsigned char>(s[j])] > 1) break;
                ans = max(ans, j - i + 1);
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
    int lengthOfLongestSubstring(string s) {
        unordered_set<char> window;
        int left = 0, ans = 0;
        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            while (window.count(s[right])) window.erase(s[left++]);
            window.insert(s[right]);
            ans = max(ans, right - left + 1);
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
    int lengthOfLongestSubstring(string s) {
        vector<int> last(256, -1);
        int left = 0, ans = 0;
        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            unsigned char c = static_cast<unsigned char>(s[right]);
            left = max(left, last[c] + 1);
            last[c] = right;
            ans = max(ans, right - left + 1);
        }
        return ans;
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：01_cpp_basics/03_arrays_strings + 02_data_structures/07_hash_tables；滑动窗口、哈希计数、双指针。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
