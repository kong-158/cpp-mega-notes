#include <algorithm>
#include <chrono>
#include <iostream>
#include <limits>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

/**
 * @file dynamic_programming_solution.cpp
 * @brief 动态规划完整参考实现。
 *
 * 复杂度总览表：
 * | 算法 / 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | fibonacci_memo / fibonacci_tab / fibonacci_optimized | O(n) | 记忆化、表格法、滚动变量 |
 * | knapsack_01_2d / knapsack_01_1d | O(nW) | 0/1 背包经典状态转移 |
 * | coin_change_min_coins | O(n·amount) | 完全背包求最少硬币数 |
 * | longest_common_subsequence_length | O(nm) | 双序列 DP |
 * | edit_distance | O(nm) | 插入删除替换三种转移 |
 * | lis_n2 / lis_nlogn | O(n^2) / O(n log n) | 两种 LIS 写法 |
 * | benchmark_dp_algorithms | 取决于被测算法 | 用于性能对比 |
 */

/** @brief 将整数数组格式化为字符串。 @param values 整数数组。 @return 格式化字符串。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::string vector_to_string(const std::vector<int>& values) {
    std::ostringstream out;
    out << "[";
    for (std::size_t i = 0; i < values.size(); ++i) {
        out << values[i];
        if (i + 1 < values.size()) {
            out << ", ";
        }
    }
    out << "]";
    return out.str();
}

/** @brief 将二维整数数组格式化为字符串。 @param values 二维数组。 @return 字符串表示。 @complexity O(总元素个数) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::string matrix_to_string(const std::vector<std::vector<int>>& values) {
    std::ostringstream out;
    out << "[";
    for (std::size_t i = 0; i < values.size(); ++i) {
        out << vector_to_string(values[i]);
        if (i + 1 < values.size()) {
            out << ", ";
        }
    }
    out << "]";
    return out.str();
}

/** @brief Fibonacci 记忆化递归内部函数。 @param n 第 n 项。 @param memo 记忆数组。 @return 第 n 项 Fibonacci 值。 @complexity O(n) @throws 若 n 非法可能产生未定义行为。 */
long long fibonacci_memo_impl(int n, std::vector<long long>& memo) {
    if (n <= 1) {
        return n;
    }
    if (memo[static_cast<std::size_t>(n)] != -1) {
        return memo[static_cast<std::size_t>(n)];
    }
    // 为什么这样做：把递归中重复出现的大量子问题缓存下来，避免指数级重算。
    memo[static_cast<std::size_t>(n)] = fibonacci_memo_impl(n - 1, memo) + fibonacci_memo_impl(n - 2, memo);
    return memo[static_cast<std::size_t>(n)];
}

/** @brief 记忆化递归求 Fibonacci。 @param n 第 n 项。 @return Fibonacci(n)。 @complexity O(n) @throws 若 n 为负则抛出 std::invalid_argument。 */
long long fibonacci_memo(int n) {
    if (n < 0) {
        throw std::invalid_argument("fibonacci_memo 的 n 不能为负");
    }
    std::vector<long long> memo(static_cast<std::size_t>(n + 1), -1);
    return fibonacci_memo_impl(n, memo);
}

/** @brief 表格法求 Fibonacci。 @param n 第 n 项。 @return Fibonacci(n)。 @complexity O(n) @throws 若 n 为负则抛出 std::invalid_argument。 */
long long fibonacci_tab(int n) {
    if (n < 0) {
        throw std::invalid_argument("fibonacci_tab 的 n 不能为负");
    }
    if (n <= 1) {
        return n;
    }
    std::vector<long long> dp(static_cast<std::size_t>(n + 1), 0);
    dp[1] = 1;
    for (int i = 2; i <= n; ++i) {
        dp[static_cast<std::size_t>(i)] = dp[static_cast<std::size_t>(i - 1)] + dp[static_cast<std::size_t>(i - 2)];
    }
    return dp[static_cast<std::size_t>(n)];
}

/** @brief 空间优化求 Fibonacci。 @param n 第 n 项。 @return Fibonacci(n)。 @complexity O(n) @throws 若 n 为负则抛出 std::invalid_argument。 */
long long fibonacci_optimized(int n) {
    if (n < 0) {
        throw std::invalid_argument("fibonacci_optimized 的 n 不能为负");
    }
    if (n <= 1) {
        return n;
    }
    long long prev2 = 0;
    long long prev1 = 1;
    for (int i = 2; i <= n; ++i) {
        const long long current = prev1 + prev2;
        prev2 = prev1;
        prev1 = current;
    }
    return prev1;
}

/** @brief 二维 DP 求 0/1 背包。 @param weights 重量数组。 @param values 价值数组。 @param capacity 背包容量。 @return 最大总价值。 @complexity O(nW) @throws 若输入长度不一致或容量为负则抛出 std::invalid_argument。 */
int knapsack_01_2d(const std::vector<int>& weights, const std::vector<int>& values, int capacity) {
    if (weights.size() != values.size() || capacity < 0) {
        throw std::invalid_argument("knapsack_01_2d 输入非法");
    }
    const int n = static_cast<int>(weights.size());
    std::vector<std::vector<int>> dp(static_cast<std::size_t>(n + 1), std::vector<int>(static_cast<std::size_t>(capacity + 1), 0));
    for (int i = 1; i <= n; ++i) {
        for (int c = 0; c <= capacity; ++c) {
            dp[static_cast<std::size_t>(i)][static_cast<std::size_t>(c)] = dp[static_cast<std::size_t>(i - 1)][static_cast<std::size_t>(c)];
            if (c >= weights[static_cast<std::size_t>(i - 1)]) {
                dp[static_cast<std::size_t>(i)][static_cast<std::size_t>(c)] = std::max(
                    dp[static_cast<std::size_t>(i)][static_cast<std::size_t>(c)],
                    dp[static_cast<std::size_t>(i - 1)][static_cast<std::size_t>(c - weights[static_cast<std::size_t>(i - 1)])] + values[static_cast<std::size_t>(i - 1)]);
            }
        }
    }
    // 时间复杂度：O(nW)，因为每个物品与每个容量状态都只转移一次。
    return dp[static_cast<std::size_t>(n)][static_cast<std::size_t>(capacity)];
}

/** @brief 一维滚动数组求 0/1 背包。 @param weights 重量数组。 @param values 价值数组。 @param capacity 背包容量。 @return 最大总价值。 @complexity O(nW) @throws 若输入长度不一致或容量为负则抛出 std::invalid_argument。 */
int knapsack_01_1d(const std::vector<int>& weights, const std::vector<int>& values, int capacity) {
    if (weights.size() != values.size() || capacity < 0) {
        throw std::invalid_argument("knapsack_01_1d 输入非法");
    }
    std::vector<int> dp(static_cast<std::size_t>(capacity + 1), 0);
    for (std::size_t i = 0; i < weights.size(); ++i) {
        for (int c = capacity; c >= weights[i]; --c) {
            // 为什么这样做：0/1 背包必须倒序枚举容量，避免同一物品在本轮被重复使用。
            dp[static_cast<std::size_t>(c)] = std::max(dp[static_cast<std::size_t>(c)], dp[static_cast<std::size_t>(c - weights[i])] + values[i]);
        }
    }
    return dp[static_cast<std::size_t>(capacity)];
}

/** @brief 求凑成 amount 的最少硬币数。 @param coins 硬币面值。 @param amount 目标金额。 @return 最少硬币数；无解返回 -1。 @complexity O(n·amount) @throws 若 amount 为负或面值非正则抛出 std::invalid_argument。 */
int coin_change_min_coins(const std::vector<int>& coins, int amount) {
    if (amount < 0) {
        throw std::invalid_argument("coin_change_min_coins 的 amount 不能为负");
    }
    for (int coin : coins) {
        if (coin <= 0) {
            throw std::invalid_argument("coin_change_min_coins 要求硬币面值为正");
        }
    }
    const int inf = amount + 1;
    std::vector<int> dp(static_cast<std::size_t>(amount + 1), inf);
    dp[0] = 0;
    for (int current = 1; current <= amount; ++current) {
        for (int coin : coins) {
            if (coin <= current) {
                dp[static_cast<std::size_t>(current)] = std::min(dp[static_cast<std::size_t>(current)], dp[static_cast<std::size_t>(current - coin)] + 1);
            }
        }
    }
    return dp[static_cast<std::size_t>(amount)] == inf ? -1 : dp[static_cast<std::size_t>(amount)];
}

/** @brief 求最长公共子序列长度。 @param a 字符串 a。 @param b 字符串 b。 @return LCS 长度。 @complexity O(nm) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
int longest_common_subsequence_length(const std::string& a, const std::string& b) {
    std::vector<std::vector<int>> dp(static_cast<std::size_t>(a.size() + 1), std::vector<int>(static_cast<std::size_t>(b.size() + 1), 0));
    for (std::size_t i = 1; i <= a.size(); ++i) {
        for (std::size_t j = 1; j <= b.size(); ++j) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = std::max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    return dp[a.size()][b.size()];
}

/** @brief 求编辑距离。 @param a 字符串 a。 @param b 字符串 b。 @return 最少编辑次数。 @complexity O(nm) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
int edit_distance(const std::string& a, const std::string& b) {
    std::vector<std::vector<int>> dp(static_cast<std::size_t>(a.size() + 1), std::vector<int>(static_cast<std::size_t>(b.size() + 1), 0));
    for (std::size_t i = 0; i <= a.size(); ++i) {
        dp[i][0] = static_cast<int>(i);
    }
    for (std::size_t j = 0; j <= b.size(); ++j) {
        dp[0][j] = static_cast<int>(j);
    }
    for (std::size_t i = 1; i <= a.size(); ++i) {
        for (std::size_t j = 1; j <= b.size(); ++j) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                dp[i][j] = 1 + std::min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
            }
        }
    }
    return dp[a.size()][b.size()];
}

/** @brief O(n^2) 求最长递增子序列长度。 @param values 数组。 @return LIS 长度。 @complexity O(n^2) @throws 不抛出异常。 */
int lis_n2(const std::vector<int>& values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<int> dp(values.size(), 1);
    int answer = 1;
    for (std::size_t i = 0; i < values.size(); ++i) {
        for (std::size_t j = 0; j < i; ++j) {
            if (values[j] < values[i]) {
                dp[i] = std::max(dp[i], dp[j] + 1);
            }
        }
        answer = std::max(answer, dp[i]);
    }
    return answer;
}

/** @brief O(n log n) 求最长递增子序列长度。 @param values 数组。 @return LIS 长度。 @complexity O(n log n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
int lis_nlogn(const std::vector<int>& values) {
    std::vector<int> tails;
    for (int value : values) {
        auto it = std::lower_bound(tails.begin(), tails.end(), value);
        if (it == tails.end()) {
            tails.push_back(value);
        } else {
            *it = value;
        }
    }
    // 为什么这样做：tails[len-1] 维护“长度为 len 的递增子序列最小可能结尾”，便于贪心 + 二分扩展。
    return static_cast<int>(tails.size());
}

/** @brief 比较若干 DP 算法的性能。 @param values LIS 输入数组。 @return 无。 @complexity 取决于被测算法规模。 @throws 传播内部异常。 */
void benchmark_dp_algorithms(const std::vector<int>& values) {
    using Clock = std::chrono::steady_clock;
    auto measure = [&](const std::string& name, const auto& fn) {
        const auto begin = Clock::now();
        const auto answer = fn();
        const auto end = Clock::now();
        std::cout << name << ": "
                  << std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count()
                  << " us, answer=" << answer << "\n";
    };

    measure("fibonacci_memo(40)", [&]() { return fibonacci_memo(40); });
    measure("fibonacci_tab(40)", [&]() { return fibonacci_tab(40); });
    measure("fibonacci_optimized(40)", [&]() { return fibonacci_optimized(40); });
    measure("lis_n2", [&]() { return lis_n2(values); });
    measure("lis_nlogn", [&]() { return lis_nlogn(values); });
}

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity 取决于测试规模。 @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] Fibonacci、背包、零钱兑换、LCS、编辑距离、LIS\n";
    std::cout << "fibonacci_memo(10) = " << fibonacci_memo(10) << "\n";
    std::cout << "fibonacci_tab(10) = " << fibonacci_tab(10) << "\n";
    std::cout << "fibonacci_optimized(10) = " << fibonacci_optimized(10) << "\n";

    const std::vector<int> weights{2, 1, 3, 2};
    const std::vector<int> values{12, 10, 20, 15};
    std::cout << "knapsack_01_2d = " << knapsack_01_2d(weights, values, 5) << "\n";
    std::cout << "knapsack_01_1d = " << knapsack_01_1d(weights, values, 5) << "\n";

    std::cout << "coin_change_min_coins([1,2,5], 11) = " << coin_change_min_coins({1, 2, 5}, 11) << "\n";
    std::cout << "LCS(abcde, ace) = " << longest_common_subsequence_length("abcde", "ace") << "\n";
    std::cout << "edit_distance(horse, ros) = " << edit_distance("horse", "ros") << "\n";

    const std::vector<int> lis_input{10, 9, 2, 5, 3, 7, 101, 18};
    std::cout << "lis_n2 = " << lis_n2(lis_input) << "\n";
    std::cout << "lis_nlogn = " << lis_nlogn(lis_input) << "\n";
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity 取决于测试规模。 @throws 不主动抛出异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 空串、空数组、无解情况、异常参数\n";
    std::cout << "coin_change_min_coins([2], 3) = " << coin_change_min_coins({2}, 3) << "\n";
    std::cout << "LCS('', 'abc') = " << longest_common_subsequence_length("", "abc") << "\n";
    std::cout << "edit_distance('', '') = " << edit_distance("", "") << "\n";
    std::cout << "lis_n2(empty) = " << lis_n2({}) << "\n";
    std::cout << "lis_nlogn(empty) = " << lis_nlogn({}) << "\n";

    try {
        (void)fibonacci_memo(-1);
    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << "\n";
    }
}

/** @brief 运行性能测试。 @param 无。 @return 无。 @complexity 取决于测试规模。 @throws 传播内部异常。 */
void run_performance_tests() {
    std::cout << "\n[性能测试] Fibonacci 与 LIS 方案对比\n";
    std::vector<int> values(2000);
    for (int i = 0; i < 2000; ++i) {
        values[static_cast<std::size_t>(i)] = (i * 37) % 997;
    }
    benchmark_dp_algorithms(values);
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity 取决于测试规模。 @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== 动态规划参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_performance_tests();
    std::cout << "===== 动态规划参考实现测试结束 =====\n";
    return 0;
}