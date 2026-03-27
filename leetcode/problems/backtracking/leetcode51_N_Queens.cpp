// ============================================================
// 题目：N 皇后 (LeetCode #51)
// 难度：Hard
// 关联课程：04_cs106B/02_recursion_advanced + 04_cs106B/07_algorithm_design
// 核心考点：回溯、剪枝、列与对角线约束
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
    vector<vector<string>> ans;
    bool ok(vector<string>& board, int row, int col, int n) {
        for (int i = 0; i < row; ++i) if (board[i][col] == 'Q') return false;
        for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; --i, --j) if (board[i][j] == 'Q') return false;
        for (int i = row - 1, j = col + 1; i >= 0 && j < n; --i, ++j) if (board[i][j] == 'Q') return false;
        return true;
    }
    void dfs(vector<string>& board, int row, int n) {
        if (row == n) { ans.push_back(board); return; }
        for (int col = 0; col < n; ++col) {
            if (!ok(board, row, col, n)) continue;
            board[row][col] = 'Q';
            dfs(board, row + 1, n);
            board[row][col] = '.';
        }
    }
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<string> board(n, string(n, '.'));
        dfs(board, 0, n);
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
    void dfs(vector<string>& board, int row, vector<int>& col, vector<int>& diag1, vector<int>& diag2, int n) {
        if (row == n) { ans.push_back(board); return; }
        for (int c = 0; c < n; ++c) {
            if (col[c] || diag1[row - c + n] || diag2[row + c]) continue;
            col[c] = diag1[row - c + n] = diag2[row + c] = 1;
            board[row][c] = 'Q';
            dfs(board, row + 1, col, diag1, diag2, n);
            board[row][c] = '.';
            col[c] = diag1[row - c + n] = diag2[row + c] = 0;
        }
    }
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<string> board(n, string(n, '.'));
        vector<int> col(n, 0), diag1(2 * n, 0), diag2(2 * n, 0);
        dfs(board, 0, col, diag1, diag2, n);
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
    vector<vector<string>> solutions;
    void place(int row, int n, int columns, int diag1, int diag2, vector<string>& board) {
        if (row == n) {
            solutions.push_back(board);
            return;
        }
        int available = ((1 << n) - 1) & (~(columns | diag1 | diag2));
        while (available) {
            int pick = available & -available;
            available -= pick;
            int col = __builtin_ctz(pick);
            board[row][col] = 'Q';
            place(row + 1, n, columns | pick, (diag1 | pick) << 1, (diag2 | pick) >> 1, board);
            board[row][col] = '.';
        }
    }
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<string> board(n, string(n, '.'));
        place(0, n, 0, 0, 0, board);
        return solutions;
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：04_cs106B/02_recursion_advanced + 04_cs106B/07_algorithm_design；回溯、剪枝、列与对角线约束。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
