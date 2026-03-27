// ============================================================
// 题目：网络延迟时间 (LeetCode #743)
// 难度：Medium
// 关联课程：02_data_structures/08_graphs + implementations/algorithms/shortest_path.cpp
// 核心考点：Dijkstra、最短路、优先队列
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        const int INF = 1e9;
        vector<vector<int>> dist(n + 1, vector<int>(n + 1, INF));
        for (int i = 1; i <= n; ++i) dist[i][i] = 0;
        for (auto& e : times) dist[e[0]][e[1]] = min(dist[e[0]][e[1]], e[2]);
        for (int m = 1; m <= n; ++m)
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= n; ++j)
                    dist[i][j] = min(dist[i][j], dist[i][m] + dist[m][j]);
        int ans = 0;
        for (int i = 1; i <= n; ++i) {
            if (dist[k][i] >= INF) return -1;
            ans = max(ans, dist[k][i]);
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
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> g(n + 1);
        for (auto& e : times) g[e[0]].push_back({e[1], e[2]});
        const int INF = 1e9;
        vector<int> dist(n + 1, INF), vis(n + 1, 0);
        dist[k] = 0;
        for (int i = 1; i <= n; ++i) {
            int x = -1;
            for (int j = 1; j <= n; ++j) if (!vis[j] && (x == -1 || dist[j] < dist[x])) x = j;
            if (x == -1 || dist[x] == INF) break;
            vis[x] = 1;
            for (auto [y, w] : g[x]) dist[y] = min(dist[y], dist[x] + w);
        }
        int ans = *max_element(dist.begin() + 1, dist.end());
        return ans >= INF ? -1 : ans;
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
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> graph(n + 1);
        for (const auto& edge : times) graph[edge[0]].push_back({edge[1], edge[2]});
        const int INF = 1e9;
        vector<int> distance(n + 1, INF);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> min_heap;
        distance[k] = 0;
        min_heap.push({0, k});
        while (!min_heap.empty()) {
            auto [current_dist, node] = min_heap.top();
            min_heap.pop();
            if (current_dist > distance[node]) continue;
            for (auto [next_node, weight] : graph[node]) {
                if (distance[next_node] > current_dist + weight) {
                    distance[next_node] = current_dist + weight;
                    min_heap.push({distance[next_node], next_node});
                }
            }
        }
        int answer = *max_element(distance.begin() + 1, distance.end());
        return answer == INF ? -1 : answer;
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：02_data_structures/08_graphs + implementations/algorithms/shortest_path.cpp；Dijkstra、最短路、优先队列。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
