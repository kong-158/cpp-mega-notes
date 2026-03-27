// ============================================================
// 题目：电话号码字母组合 (LeetCode #17)
// 难度：Medium
// 关联课程：04_cs106B/02_recursion_advanced + 01_cpp_basics/03_arrays_strings
// 核心考点：回溯、字符串构造、映射表
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        vector<string> mapping = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
        vector<string> ans = {""};
        for (char d : digits) {
            vector<string> next;
            for (const string& s : ans) {
                for (char c : mapping[d - '0']) next.push_back(s + c);
            }
            ans = move(next);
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
    vector<string> ans;
    vector<string> mapping = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
    void dfs(string& digits, int idx, string& path) {
        if (idx == static_cast<int>(digits.size())) { ans.push_back(path); return; }
        for (char c : mapping[digits[idx] - '0']) {
            path.push_back(c);
            dfs(digits, idx + 1, path);
            path.pop_back();
        }
    }
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        string path;
        dfs(digits, 0, path);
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
    const vector<string> keypad = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
    vector<string> combinations;
    void backtrack(const string& digits, int index, string& current) {
        if (index == static_cast<int>(digits.size())) {
            combinations.push_back(current);
            return;
        }
        for (char letter : keypad[digits[index] - '0']) {
            current.push_back(letter);
            backtrack(digits, index + 1, current);
            current.pop_back();
        }
    }
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        string current;
        backtrack(digits, 0, current);
        return combinations;
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：04_cs106B/02_recursion_advanced + 01_cpp_basics/03_arrays_strings；回溯、字符串构造、映射表。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
