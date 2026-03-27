// ============================================================
// 题目：最小覆盖子串 (LeetCode #76)
// 难度：Hard
// 关联课程：01_cpp_basics/03_arrays_strings + 02_data_structures/07_hash_tables
// 核心考点：滑动窗口、计数数组、窗口收缩
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
public:
    string minWindow(string s, string t) {
        vector<int> need(128, 0);
        for (char c : t) ++need[c];
        int best_len = INT_MAX, best_start = 0;
        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            vector<int> freq(128, 0);
            for (int j = i; j < static_cast<int>(s.size()); ++j) {
                ++freq[s[j]];
                bool ok = true;
                for (int c = 0; c < 128; ++c) {
                    if (freq[c] < need[c]) {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    if (j - i + 1 < best_len) {
                        best_len = j - i + 1;
                        best_start = i;
                    }
                    break;
                }
            }
        }
        return best_len == INT_MAX ? "" : s.substr(best_start, best_len);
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
    string minWindow(string s, string t) {
        unordered_map<char, int> need, window;
        for (char c : t) ++need[c];
        int valid = 0, left = 0, start = 0, len = INT_MAX;
        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            char c = s[right];
            if (need.count(c) && ++window[c] == need[c]) ++valid;
            while (valid == static_cast<int>(need.size())) {
                if (right - left + 1 < len) {
                    len = right - left + 1;
                    start = left;
                }
                char d = s[left++];
                if (need.count(d) && window[d]-- == need[d]) --valid;
            }
        }
        return len == INT_MAX ? "" : s.substr(start, len);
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
    string minWindow(string s, string t) {
        vector<int> need(128, 0);
        for (char c : t) ++need[c];
        int missing = static_cast<int>(t.size());
        int left = 0, best_start = 0, best_len = INT_MAX;
        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            if (need[s[right]] > 0) --missing;
            --need[s[right]];
            while (missing == 0) {
                if (right - left + 1 < best_len) {
                    best_len = right - left + 1;
                    best_start = left;
                }
                ++need[s[left]];
                if (need[s[left]] > 0) ++missing;
                ++left;
            }
        }
        return best_len == INT_MAX ? "" : s.substr(best_start, best_len);
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：01_cpp_basics/03_arrays_strings + 02_data_structures/07_hash_tables；滑动窗口、计数数组、窗口收缩。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
