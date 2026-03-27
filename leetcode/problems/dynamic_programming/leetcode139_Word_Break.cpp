// ============================================================
// 题目：单词拆分 (LeetCode #139)
// 难度：Medium
// 关联课程：04_cs106B/06_dynamic_programming + 02_data_structures/07_hash_tables
// 核心考点：字符串 DP、字典匹配、前缀划分
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
    bool dfs(string s, unordered_set<string>& dict) {
        if (s.empty()) return true;
        for (int i = 1; i <= static_cast<int>(s.size()); ++i) {
            if (dict.count(s.substr(0, i)) && dfs(s.substr(i), dict)) return true;
        }
        return false;
    }
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        return dfs(s, dict);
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
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        int n = static_cast<int>(s.size());
        vector<bool> dp(n + 1, false);
        dp[0] = true;
        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (dp[j] && dict.count(s.substr(j, i - j))) {
                    dp[i] = true;
                    break;
                }
            }
        }
        return dp[n];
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
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dictionary(wordDict.begin(), wordDict.end());
        int max_word_length = 0;
        for (const string& word : wordDict) max_word_length = max(max_word_length, static_cast<int>(word.size()));
        vector<bool> can_break(s.size() + 1, false);
        can_break[0] = true;
        for (int end = 1; end <= static_cast<int>(s.size()); ++end) {
            for (int start = max(0, end - max_word_length); start < end; ++start) {
                if (can_break[start] && dictionary.count(s.substr(start, end - start))) {
                    can_break[end] = true;
                    break;
                }
            }
        }
        return can_break[s.size()];
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：04_cs106B/06_dynamic_programming + 02_data_structures/07_hash_tables；字符串 DP、字典匹配、前缀划分。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
