// ============================================================
// 题目：编辑距离 (LeetCode #72)
// 难度：Medium
// 关联课程：04_cs106B/06_dynamic_programming
// 核心考点：字符串 DP、插删改、状态定义
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
public:
    int minDistance(string word1, string word2) {
        if (word1.empty()) return static_cast<int>(word2.size());
        if (word2.empty()) return static_cast<int>(word1.size());
        if (word1.back() == word2.back()) return minDistance(word1.substr(0, word1.size() - 1), word2.substr(0, word2.size() - 1));
        return 1 + min({minDistance(word1.substr(0, word1.size() - 1), word2), minDistance(word1, word2.substr(0, word2.size() - 1)), minDistance(word1.substr(0, word1.size() - 1), word2.substr(0, word2.size() - 1))});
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
    int minDistance(string word1, string word2) {
        int m = static_cast<int>(word1.size()), n = static_cast<int>(word2.size());
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        for (int i = 0; i <= m; ++i) dp[i][0] = i;
        for (int j = 0; j <= n; ++j) dp[0][j] = j;
        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (word1[i - 1] == word2[j - 1]) dp[i][j] = dp[i - 1][j - 1];
                else dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
            }
        }
        return dp[m][n];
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
    int minDistance(string word1, string word2) {
        int m = static_cast<int>(word1.size()), n = static_cast<int>(word2.size());
        vector<int> prev(n + 1), cur(n + 1);
        iota(prev.begin(), prev.end(), 0);
        for (int i = 1; i <= m; ++i) {
            cur[0] = i;
            for (int j = 1; j <= n; ++j) {
                if (word1[i - 1] == word2[j - 1]) cur[j] = prev[j - 1];
                else cur[j] = 1 + min({prev[j], cur[j - 1], prev[j - 1]});
            }
            swap(prev, cur);
        }
        return prev[n];
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：04_cs106B/06_dynamic_programming；字符串 DP、插删改、状态定义。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
