// ============================================================
// 题目：找到字符串中所有字母异位词 (LeetCode #438)
// 难度：Medium
// 关联课程：01_cpp_basics/03_arrays_strings + 02_data_structures/07_hash_tables
// 核心考点：固定长度滑动窗口、频次数组、字符串比较
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> ans;
        string sorted_p = p;
        sort(sorted_p.begin(), sorted_p.end());
        for (int i = 0; i + static_cast<int>(p.size()) <= static_cast<int>(s.size()); ++i) {
            string sub = s.substr(i, p.size());
            sort(sub.begin(), sub.end());
            if (sub == sorted_p) ans.push_back(i);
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
    vector<int> findAnagrams(string s, string p) {
        vector<int> need(26, 0), window(26, 0), ans;
        for (char c : p) ++need[c - 'a'];
        int m = static_cast<int>(p.size());
        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            ++window[s[i] - 'a'];
            if (i >= m) --window[s[i - m] - 'a'];
            if (i >= m - 1 && window == need) ans.push_back(i - m + 1);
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
    vector<int> findAnagrams(string s, string p) {
        vector<int> diff(26, 0), ans;
        for (char c : p) ++diff[c - 'a'];
        int left = 0, need = static_cast<int>(p.size());
        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            if (diff[s[right] - 'a'] > 0) --need;
            --diff[s[right] - 'a'];
            if (right - left + 1 > static_cast<int>(p.size())) {
                if (diff[s[left] - 'a'] >= 0) ++need;
                ++diff[s[left] - 'a'];
                ++left;
            }
            if (need == 0) ans.push_back(left);
        }
        return ans;
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：01_cpp_basics/03_arrays_strings + 02_data_structures/07_hash_tables；固定长度滑动窗口、频次数组、字符串比较。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
