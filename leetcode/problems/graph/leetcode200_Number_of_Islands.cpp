// ============================================================
// 题目：岛屿数量 (LeetCode #200)
// 难度：Medium
// 关联课程：02_data_structures/08_graphs + 04_cs106B/05_graph_theory
// 核心考点：网格 DFS/BFS、连通块、访问标记
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
    void dfs(vector<vector<char>>& grid, int i, int j) {
        int m = static_cast<int>(grid.size()), n = static_cast<int>(grid[0].size());
        if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] != '1') return;
        grid[i][j] = '0';
        dfs(grid, i + 1, j); dfs(grid, i - 1, j); dfs(grid, i, j + 1); dfs(grid, i, j - 1);
    }
public:
    int numIslands(vector<vector<char>>& grid) {
        int ans = 0;
        for (int i = 0; i < static_cast<int>(grid.size()); ++i) {
            for (int j = 0; j < static_cast<int>(grid[0].size()); ++j) {
                if (grid[i][j] == '1') {
                    ++ans;
                    dfs(grid, i, j);
                }
            }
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
    int numIslands(vector<vector<char>>& grid) {
        int m = static_cast<int>(grid.size()), n = static_cast<int>(grid[0].size()), ans = 0;
        int dirs[5] = {1, 0, -1, 0, 1};
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] != '1') continue;
                ++ans;
                queue<pair<int, int>> q;
                q.push({i, j});
                grid[i][j] = '0';
                while (!q.empty()) {
                    auto [x, y] = q.front(); q.pop();
                    for (int d = 0; d < 4; ++d) {
                        int nx = x + dirs[d], ny = y + dirs[d + 1];
                        if (nx >= 0 && nx < m && ny >= 0 && ny < n && grid[nx][ny] == '1') {
                            grid[nx][ny] = '0';
                            q.push({nx, ny});
                        }
                    }
                }
            }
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
    void flood(vector<vector<char>>& grid, int i, int j) {
        if (i < 0 || i >= static_cast<int>(grid.size()) || j < 0 || j >= static_cast<int>(grid[0].size()) || grid[i][j] != '1') return;
        grid[i][j] = '0';
        flood(grid, i + 1, j);
        flood(grid, i - 1, j);
        flood(grid, i, j + 1);
        flood(grid, i, j - 1);
    }
public:
    int numIslands(vector<vector<char>>& grid) {
        int island_count = 0;
        for (int row = 0; row < static_cast<int>(grid.size()); ++row) {
            for (int col = 0; col < static_cast<int>(grid[0].size()); ++col) {
                if (grid[row][col] == '1') {
                    ++island_count;
                    flood(grid, row, col);
                }
            }
        }
        return island_count;
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：02_data_structures/08_graphs + 04_cs106B/05_graph_theory；网格 DFS/BFS、连通块、访问标记。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
