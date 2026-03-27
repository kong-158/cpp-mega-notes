// ============================================================
// 题目：单词接龙 (LeetCode #127)
// 难度：Hard
// 关联课程：02_data_structures/08_graphs + 04_cs106B/05_graph_theory
// 核心考点：BFS、最短路径、状态图建模
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
    bool oneDiff(const string& a, const string& b) {
        int diff = 0;
        for (int i = 0; i < static_cast<int>(a.size()); ++i) diff += a[i] != b[i];
        return diff == 1;
    }
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        vector<string> words = wordList;
        words.push_back(beginWord);
        int n = static_cast<int>(words.size());
        int end = -1;
        for (int i = 0; i < n; ++i) if (words[i] == endWord) end = i;
        if (end == -1) return 0;
        vector<vector<int>> g(n);
        for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) if (oneDiff(words[i], words[j])) g[i].push_back(j), g[j].push_back(i);
        queue<int> q; vector<int> dist(n, -1); q.push(n - 1); dist[n - 1] = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (u == end) return dist[u];
            for (int v : g[u]) if (dist[v] == -1) dist[v] = dist[u] + 1, q.push(v);
        }
        return 0;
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
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if (!dict.count(endWord)) return 0;
        queue<pair<string, int>> q;
        q.push({beginWord, 1});
        dict.erase(beginWord);
        while (!q.empty()) {
            auto [word, step] = q.front(); q.pop();
            if (word == endWord) return step;
            for (int i = 0; i < static_cast<int>(word.size()); ++i) {
                string next = word;
                for (char c = 'a'; c <= 'z'; ++c) {
                    next[i] = c;
                    if (dict.count(next)) {
                        dict.erase(next);
                        q.push({next, step + 1});
                    }
                }
            }
        }
        return 0;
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
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dictionary(wordList.begin(), wordList.end());
        if (!dictionary.count(endWord)) return 0;
        unordered_set<string> begin_frontier{beginWord}, end_frontier{endWord};
        int steps = 1;
        while (!begin_frontier.empty() && !end_frontier.empty()) {
            if (begin_frontier.size() > end_frontier.size()) swap(begin_frontier, end_frontier);
            unordered_set<string> next_frontier;
            for (const string& word : begin_frontier) dictionary.erase(word);
            for (const string& word : begin_frontier) {
                string candidate = word;
                for (int i = 0; i < static_cast<int>(candidate.size()); ++i) {
                    char original = candidate[i];
                    for (char ch = 'a'; ch <= 'z'; ++ch) {
                        candidate[i] = ch;
                        if (end_frontier.count(candidate)) return steps + 1;
                        if (dictionary.count(candidate)) next_frontier.insert(candidate);
                    }
                    candidate[i] = original;
                }
            }
            begin_frontier = move(next_frontier);
            ++steps;
        }
        return 0;
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：02_data_structures/08_graphs + 04_cs106B/05_graph_theory；BFS、最短路径、状态图建模。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
