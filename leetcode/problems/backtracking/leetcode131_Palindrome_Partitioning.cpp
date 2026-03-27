// ============================================================
// 题目：分割回文串 (LeetCode #131)
// 难度：Medium
// 关联课程：04_cs106B/02_recursion_advanced + 04_cs106B/06_dynamic_programming
// 核心考点：回溯、回文判断、分割枚举
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
    bool isPal(const string& s) {
        int l = 0, r = static_cast<int>(s.size()) - 1;
        while (l < r) if (s[l++] != s[r--]) return false;
        return true;
    }
    vector<vector<string>> ans;
    void dfs(string s, vector<string>& path) {
        if (s.empty()) { ans.push_back(path); return; }
        for (int i = 1; i <= static_cast<int>(s.size()); ++i) {
            string left = s.substr(0, i);
            if (!isPal(left)) continue;
            path.push_back(left);
            dfs(s.substr(i), path);
            path.pop_back();
        }
    }
public:
    vector<vector<string>> partition(string s) {
        vector<string> path;
        dfs(s, path);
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
    vector<vector<string>> ans;
    vector<vector<int>> pal;
    void dfs(string& s, int start, vector<string>& path) {
        if (start == static_cast<int>(s.size())) { ans.push_back(path); return; }
        for (int end = start; end < static_cast<int>(s.size()); ++end) {
            if (!pal[start][end]) continue;
            path.push_back(s.substr(start, end - start + 1));
            dfs(s, end + 1, path);
            path.pop_back();
        }
    }
public:
    vector<vector<string>> partition(string s) {
        int n = static_cast<int>(s.size());
        pal.assign(n, vector<int>(n, 0));
        for (int i = n - 1; i >= 0; --i)
            for (int j = i; j < n; ++j)
                pal[i][j] = s[i] == s[j] && (j - i < 2 || pal[i + 1][j - 1]);
        vector<string> path;
        dfs(s, 0, path);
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
    vector<vector<string>> results;
    vector<vector<bool>> is_palindrome;
    void backtrack(const string& s, int start, vector<string>& current) {
        if (start == static_cast<int>(s.size())) {
            results.push_back(current);
            return;
        }
        for (int end = start; end < static_cast<int>(s.size()); ++end) {
            if (!is_palindrome[start][end]) continue;
            current.push_back(s.substr(start, end - start + 1));
            backtrack(s, end + 1, current);
            current.pop_back();
        }
    }
public:
    vector<vector<string>> partition(string s) {
        int n = static_cast<int>(s.size());
        is_palindrome.assign(n, vector<bool>(n, false));
        for (int left = n - 1; left >= 0; --left) {
            for (int right = left; right < n; ++right) {
                is_palindrome[left][right] = (s[left] == s[right]) && (right - left <= 2 || is_palindrome[left + 1][right - 1]);
            }
        }
        vector<string> current;
        backtrack(s, 0, current);
        return results;
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：04_cs106B/02_recursion_advanced + 04_cs106B/06_dynamic_programming；回溯、回文判断、分割枚举。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
