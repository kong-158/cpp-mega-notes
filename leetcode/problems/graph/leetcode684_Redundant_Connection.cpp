// ============================================================
// 题目：冗余连接 (LeetCode #684)
// 难度：Medium
// 关联课程：02_data_structures/08_graphs + implementations/data_structures/union_find.cpp
// 核心考点：并查集、成环检测、图连通
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
    bool hasPath(int u, int target, vector<vector<int>>& g, vector<int>& vis) {
        if (u == target) return true;
        vis[u] = 1;
        for (int v : g[u]) if (!vis[v] && hasPath(v, target, g, vis)) return true;
        return false;
    }
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = static_cast<int>(edges.size());
        vector<vector<int>> g(n + 1);
        for (auto& e : edges) {
            vector<int> vis(n + 1, 0);
            if (!g[e[0]].empty() && !g[e[1]].empty() && hasPath(e[0], e[1], g, vis)) return e;
            g[e[0]].push_back(e[1]);
            g[e[1]].push_back(e[0]);
        }
        return {};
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
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = static_cast<int>(edges.size());
        vector<int> parent(n + 1);
        iota(parent.begin(), parent.end(), 0);
        function<int(int)> find = [&](int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); };
        for (auto& e : edges) {
            int fx = find(e[0]), fy = find(e[1]);
            if (fx == fy) return e;
            parent[fx] = fy;
        }
        return {};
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
    vector<int> parent, rankv;
    int findRoot(int x) {
        if (parent[x] != x) parent[x] = findRoot(parent[x]);
        return parent[x];
    }
    bool unite(int a, int b) {
        int root_a = findRoot(a), root_b = findRoot(b);
        if (root_a == root_b) return false;
        if (rankv[root_a] < rankv[root_b]) swap(root_a, root_b);
        parent[root_b] = root_a;
        if (rankv[root_a] == rankv[root_b]) ++rankv[root_a];
        return true;
    }
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = static_cast<int>(edges.size());
        parent.resize(n + 1);
        rankv.assign(n + 1, 0);
        iota(parent.begin(), parent.end(), 0);
        for (const auto& edge : edges) {
            if (!unite(edge[0], edge[1])) return edge;
        }
        return {};
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：02_data_structures/08_graphs + implementations/data_structures/union_find.cpp；并查集、成环检测、图连通。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
