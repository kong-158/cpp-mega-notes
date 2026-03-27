// ============================================================
// 题目：戳气球 (LeetCode #312)
// 难度：Hard
// 关联课程：04_cs106B/06_dynamic_programming + 04_cs106B/07_algorithm_design
// 核心考点：区间 DP、最后一步思维、分治记忆化
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class Solution {
    int solve(vector<int> nums) {
        if (nums.size() == 2) return 0;
        int ans = 0;
        for (int i = 1; i + 1 < static_cast<int>(nums.size()); ++i) {
            int gain = nums[i - 1] * nums[i] * nums[i + 1];
            vector<int> next = nums;
            next.erase(next.begin() + i);
            ans = max(ans, gain + solve(next));
        }
        return ans;
    }
public:
    int maxCoins(vector<int>& nums) {
        nums.insert(nums.begin(), 1);
        nums.push_back(1);
        return solve(nums);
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
    vector<vector<int>> memo;
    int dfs(vector<int>& nums, int l, int r) {
        if (l + 1 == r) return 0;
        if (memo[l][r] != -1) return memo[l][r];
        int ans = 0;
        for (int k = l + 1; k < r; ++k) ans = max(ans, nums[l] * nums[k] * nums[r] + dfs(nums, l, k) + dfs(nums, k, r));
        return memo[l][r] = ans;
    }
public:
    int maxCoins(vector<int>& nums) {
        nums.insert(nums.begin(), 1);
        nums.push_back(1);
        int n = static_cast<int>(nums.size());
        memo.assign(n, vector<int>(n, -1));
        return dfs(nums, 0, n - 1);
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
    int maxCoins(vector<int>& nums) {
        vector<int> balloons{1};
        balloons.insert(balloons.end(), nums.begin(), nums.end());
        balloons.push_back(1);
        int n = static_cast<int>(balloons.size());
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int len = 3; len <= n; ++len) {
            for (int left = 0; left + len - 1 < n; ++left) {
                int right = left + len - 1;
                for (int last = left + 1; last < right; ++last) {
                    dp[left][right] = max(dp[left][right], balloons[left] * balloons[last] * balloons[right] + dp[left][last] + dp[last][right]);
                }
            }
        }
        return dp[0][n - 1];
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：04_cs106B/06_dynamic_programming + 04_cs106B/07_algorithm_design；区间 DP、最后一步思维、分治记忆化。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
