// ============================================================
// 题目：课程表 (LeetCode #207)
// 难度：Medium
// 关联课程：02_data_structures/08_graphs + 04_cs106B/05_graph_theory
// 核心考点：拓扑排序、入度、环检测
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
    bool dfs(int u, vector<vector<int>>& g, vector<int>& state) {
        state[u] = 1;
        for (int v : g[u]) {
            if (state[v] == 1) return false;
            if (state[v] == 0 && !dfs(v, g, state)) return false;
        }
        state[u] = 2;
        return true;
    }
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> g(numCourses);
        for (auto& e : prerequisites) g[e[1]].push_back(e[0]);
        vector<int> state(numCourses, 0);
        for (int i = 0; i < numCourses; ++i) if (state[i] == 0 && !dfs(i, g, state)) return false;
        return true;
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
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> g(numCourses);
        vector<int> indeg(numCourses, 0);
        for (auto& e : prerequisites) {
            g[e[1]].push_back(e[0]);
            ++indeg[e[0]];
        }
        queue<int> q;
        for (int i = 0; i < numCourses; ++i) if (indeg[i] == 0) q.push(i);
        int cnt = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            ++cnt;
            for (int v : g[u]) if (--indeg[v] == 0) q.push(v);
        }
        return cnt == numCourses;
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
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> graph(numCourses);
        vector<int> indegree(numCourses, 0);
        for (const auto& edge : prerequisites) {
            graph[edge[1]].push_back(edge[0]);
            ++indegree[edge[0]];
        }
        queue<int> ready_courses;
        for (int course = 0; course < numCourses; ++course) if (indegree[course] == 0) ready_courses.push(course);
        int studied = 0;
        while (!ready_courses.empty()) {
            int current = ready_courses.front();
            ready_courses.pop();
            ++studied;
            for (int next : graph[current]) {
                if (--indegree[next] == 0) ready_courses.push(next);
            }
        }
        return studied == numCourses;
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：02_data_structures/08_graphs + 04_cs106B/05_graph_theory；拓扑排序、入度、环检测。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
