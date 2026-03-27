// 练习文件：动态规划（Dynamic Programming）
// notes/ 章节路径：
// 1. notes/04_cs106B/06_dynamic_programming.md
// 2. notes/04_cs106B/07_algorithm_design.md
// 3. notes/02_data_structures/01_complexity_analysis.md
// 4. notes/03_cs106L/03_stl_containers.md
// 核心知识点列表：
// - DP 三要素：状态定义、状态转移、初始条件
// - 记忆化搜索 vs 自底向上表格法
// - 空间优化：滚动数组、只保留必要状态
// - 序列 DP：LCS、编辑距离、LIS
// - 背包模型与完全背包 / 0-1 背包的枚举方向差异
// 复杂度总览表（留空让我填）：
// | 算法 / 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <stdexcept>
#include <string>
#include <vector>

std::string vector_to_string(const std::vector<int>& values);
std::string matrix_to_string(const std::vector<std::vector<int>>& values);
long long fibonacci_memo_impl(int n, std::vector<long long>& memo);
long long fibonacci_memo(int n);
long long fibonacci_tab(int n);
long long fibonacci_optimized(int n);
int knapsack_01_2d(const std::vector<int>& weights, const std::vector<int>& values, int capacity);
int knapsack_01_1d(const std::vector<int>& weights, const std::vector<int>& values, int capacity);
int coin_change_min_coins(const std::vector<int>& coins, int amount);
int longest_common_subsequence_length(const std::string& a, const std::string& b);
int edit_distance(const std::string& a, const std::string& b);
int lis_n2(const std::vector<int>& values);
int lis_nlogn(const std::vector<int>& values);
void benchmark_dp_algorithms(const std::vector<int>& values);

std::string vector_to_string(const std::vector<int>& values) {
    // TODO: 把整数数组格式化为字符串。
    // HINT: 输出成 [1, 2, 3] 便于调试。
    // HINT: LIS、背包等测试打印时会复用。
    throw std::logic_error("TODO: 实现 vector_to_string");
}

std::string matrix_to_string(const std::vector<std::vector<int>>& values) {
    // TODO: 把二维整数数组格式化为字符串。
    // HINT: 可以逐行调用 vector_to_string。
    // HINT: 若以后要打印 DP 表，这会很有用。
    throw std::logic_error("TODO: 实现 matrix_to_string");
}

long long fibonacci_memo_impl(int n, std::vector<long long>& memo) {
    // TODO: 实现 Fibonacci 的记忆化递归。
    // HINT: 先写 n<=1 的递归基。
    // HINT: 若 memo[n] 已算过，直接返回缓存值。
    throw std::logic_error("TODO: 实现 fibonacci_memo_impl");
}

long long fibonacci_memo(int n) {
    // TODO: 对外提供记忆化 Fibonacci 接口。
    // HINT: 先检查 n 是否为负。
    // HINT: 创建 memo 数组后调用递归实现。
    throw std::logic_error("TODO: 实现 fibonacci_memo");
}

long long fibonacci_tab(int n) {
    // TODO: 用自底向上表格法求 Fibonacci。
    // HINT: dp[i] 可由 dp[i-1] 和 dp[i-2] 转移而来。
    // HINT: 注意 n=0 和 n=1 的初始化。
    throw std::logic_error("TODO: 实现 fibonacci_tab");
}

long long fibonacci_optimized(int n) {
    // TODO: 用 O(1) 额外空间求 Fibonacci。
    // HINT: 实际只需保留前两项。
    // HINT: 用 prev2 / prev1 / current 一类变量即可。
    throw std::logic_error("TODO: 实现 fibonacci_optimized");
}

int knapsack_01_2d(const std::vector<int>& weights, const std::vector<int>& values, int capacity) {
    // TODO: 实现二维 DP 版本的 0/1 背包。
    // HINT: dp[i][c] 表示前 i 个物品、容量 c 下的最优值。
    // HINT: 当前物品可以选择“不拿”或“拿”。
    throw std::logic_error("TODO: 实现 knapsack_01_2d");
}

int knapsack_01_1d(const std::vector<int>& weights, const std::vector<int>& values, int capacity) {
    // TODO: 实现一维滚动数组版 0/1 背包。
    // HINT: 容量必须倒序枚举，避免同一物品重复使用。
    // HINT: 这正是 0/1 背包与完全背包常见区别之一。
    throw std::logic_error("TODO: 实现 knapsack_01_1d");
}

int coin_change_min_coins(const std::vector<int>& coins, int amount) {
    // TODO: 实现最少硬币数问题。
    // HINT: dp[x] 表示凑出金额 x 的最少硬币数。
    // HINT: 若最终仍不可达，应返回 -1。
    throw std::logic_error("TODO: 实现 coin_change_min_coins");
}

int longest_common_subsequence_length(const std::string& a, const std::string& b) {
    // TODO: 实现最长公共子序列长度。
    // HINT: 若 a[i-1]==b[j-1]，可由左上角状态 +1。
    // HINT: 否则在“去掉 a 当前字符”和“去掉 b 当前字符”中取较大者。
    throw std::logic_error("TODO: 实现 longest_common_subsequence_length");
}

int edit_distance(const std::string& a, const std::string& b) {
    // TODO: 实现编辑距离。
    // HINT: 常见操作有插入、删除、替换。
    // HINT: 当当前字符相等时，可以直接继承左上角状态。
    throw std::logic_error("TODO: 实现 edit_distance");
}

int lis_n2(const std::vector<int>& values) {
    // TODO: 实现 O(n^2) 的 LIS。
    // HINT: dp[i] 可定义为“以 values[i] 结尾的 LIS 长度”。
    // HINT: 枚举所有 j<i 且 values[j]<values[i] 的转移来源。
    throw std::logic_error("TODO: 实现 lis_n2");
}

int lis_nlogn(const std::vector<int>& values) {
    // TODO: 实现 O(n log n) 的 LIS。
    // HINT: tails[len-1] 常表示长度为 len 的递增子序列最小结尾。
    // HINT: 可用 lower_bound 找当前值应更新的位置。
    throw std::logic_error("TODO: 实现 lis_nlogn");
}

void benchmark_dp_algorithms(const std::vector<int>& values) {
    // TODO: 对比不同 DP 实现的耗时。
    // HINT: 可对 Fibonacci 三种实现与 LIS 两种实现分别计时。
    // HINT: 同时打印结果，避免只测时间不校验答案。
}

int main() {
    // 测试用例输入数据（正常）：Fibonacci n=10；背包 weights=[2,1,3,2], values=[12,10,20,15], capacity=5；LCS("abcde","ace")；编辑距离("horse","ros")；LIS 输入 [10,9,2,5,3,7,101,18]
    // 预期输出提示：三种 Fibonacci 应一致；二维/一维背包答案应一致；LCS、编辑距离、LIS 结果应与参考答案一致。

    // 测试用例输入数据（边界）：空串、空数组、amount 无解、非法 n
    // 预期输出提示：无解的 coin change 返回 -1；空串相关序列 DP 应正确；非法参数应报错。

    // 测试用例输入数据（性能）：较大的 LIS 输入与 Fibonacci(40)
    // 预期输出提示：应打印不同 DP 写法的性能对比。

    return 0;
}