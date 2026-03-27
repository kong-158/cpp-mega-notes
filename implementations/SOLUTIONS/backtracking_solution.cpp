#include <algorithm>
#include <chrono>
#include <cmath>
#include <functional>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

/**
 * @file backtracking_solution.cpp
 * @brief 回溯算法完整参考实现。
 *
 * 复杂度总览表：
 * | 算法 / 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | generate_subsets | O(n·2^n) | 每个元素选或不选 |
 * | generate_combinations | O(C(n,k)·k) | 枚举固定长度组合 |
 * | generate_permutations | O(n·n!) | 逐位置尝试所有可选元素 |
 * | combination_sum | 指数级 | 搜索所有和为目标值的组合 |
 * | solve_n_queens | 近似 O(n!) | 按行放皇后并剪枝 |
 * | solve_sudoku | 指数级 | 深搜 + 合法性剪枝 |
 * | benchmark_backtracking | 取决于被测算法 | 比较搜索规模与耗时 |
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

/** @brief 将字符串数组格式化为字符串。 @param values 字符串数组。 @return 字符串表示。 @complexity O(总字符数) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::string string_vector_to_string(const std::vector<std::string>& values) {
    std::ostringstream out;
    out << "[";
    for (std::size_t i = 0; i < values.size(); ++i) {
        out << '"' << values[i] << '"';
        if (i + 1 < values.size()) {
            out << ", ";
        }
    }
    out << "]";
    return out.str();
}

/** @brief 将字符串矩阵格式化为字符串。 @param values 二维字符串数组。 @return 字符串表示。 @complexity O(总字符数) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::string string_matrix_to_string(const std::vector<std::vector<std::string>>& values) {
    std::ostringstream out;
    out << "[";
    for (std::size_t i = 0; i < values.size(); ++i) {
        out << string_vector_to_string(values[i]);
        if (i + 1 < values.size()) {
            out << ", ";
        }
    }
    out << "]";
    return out.str();
}

/** @brief 生成所有子集的递归实现。 @param values 原数组。 @param index 当前处理位置。 @param path 当前路径。 @param result 结果集。 @return 无。 @complexity O(n·2^n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
void generate_subsets_impl(const std::vector<int>& values, int index, std::vector<int>& path, std::vector<std::vector<int>>& result) {
    if (index == static_cast<int>(values.size())) {
        result.push_back(path);
        return;
    }

    // 为什么这样做：每个位置只有“选”或“不选”两种决策，天然形成二叉决策树。
    generate_subsets_impl(values, index + 1, path, result);

    path.push_back(values[static_cast<std::size_t>(index)]);
    generate_subsets_impl(values, index + 1, path, result);
    path.pop_back();
}

/** @brief 生成所有子集。 @param values 原数组。 @return 所有子集。 @complexity O(n·2^n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::vector<std::vector<int>> generate_subsets(const std::vector<int>& values) {
    std::vector<std::vector<int>> result;
    std::vector<int> path;
    generate_subsets_impl(values, 0, path, result);
    return result;
}

/** @brief 生成固定长度组合的递归实现。 @param values 原数组。 @param start 起始下标。 @param k 还需选择多少个。 @param path 当前路径。 @param result 结果集。 @return 无。 @complexity O(C(n,k)·k) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
void generate_combinations_impl(const std::vector<int>& values, int start, int k, std::vector<int>& path, std::vector<std::vector<int>>& result) {
    if (k == 0) {
        result.push_back(path);
        return;
    }

    for (int i = start; i <= static_cast<int>(values.size()) - k; ++i) {
        // 为什么这样做：上界写成 size-k，可以提前保证后面还剩足够元素，属于经典剪枝。
        path.push_back(values[static_cast<std::size_t>(i)]);
        generate_combinations_impl(values, i + 1, k - 1, path, result);
        path.pop_back();
    }
}

/** @brief 生成所有长度为 k 的组合。 @param values 原数组。 @param k 组合长度。 @return 所有组合。 @complexity O(C(n,k)·k) @throws 若 k 非法则抛出 std::invalid_argument。 */
std::vector<std::vector<int>> generate_combinations(const std::vector<int>& values, int k) {
    if (k < 0 || k > static_cast<int>(values.size())) {
        throw std::invalid_argument("generate_combinations 的 k 非法");
    }
    std::vector<std::vector<int>> result;
    std::vector<int> path;
    generate_combinations_impl(values, 0, k, path, result);
    return result;
}

/** @brief 生成全排列的递归实现。 @param values 原数组。 @param used 使用标记。 @param path 当前路径。 @param result 结果集。 @return 无。 @complexity O(n·n!) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
void generate_permutations_impl(const std::vector<int>& values, std::vector<bool>& used, std::vector<int>& path, std::vector<std::vector<int>>& result) {
    if (path.size() == values.size()) {
        result.push_back(path);
        return;
    }

    for (std::size_t i = 0; i < values.size(); ++i) {
        if (used[i]) {
            continue;
        }
        used[i] = true;
        path.push_back(values[i]);
        generate_permutations_impl(values, used, path, result);
        path.pop_back();
        used[i] = false;
    }
}

/** @brief 生成全排列。 @param values 原数组。 @return 所有排列。 @complexity O(n·n!) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::vector<std::vector<int>> generate_permutations(const std::vector<int>& values) {
    std::vector<std::vector<int>> result;
    std::vector<int> path;
    std::vector<bool> used(values.size(), false);
    generate_permutations_impl(values, used, path, result);
    return result;
}

/** @brief 组合总和递归实现。 @param candidates 候选数组。 @param start 起始下标。 @param target 剩余目标和。 @param path 当前路径。 @param result 结果集。 @return 无。 @complexity 指数级 @throws 可能因内存分配失败抛出 std::bad_alloc。 */
void combination_sum_impl(const std::vector<int>& candidates, int start, int target, std::vector<int>& path, std::vector<std::vector<int>>& result) {
    if (target == 0) {
        result.push_back(path);
        return;
    }
    for (int i = start; i < static_cast<int>(candidates.size()); ++i) {
        if (candidates[static_cast<std::size_t>(i)] > target) {
            break;
        }
        // 为什么这样做：数组预排序后，一旦当前数已经大于剩余 target，后面更大的数也不可能可行。
        path.push_back(candidates[static_cast<std::size_t>(i)]);
        combination_sum_impl(candidates, i, target - candidates[static_cast<std::size_t>(i)], path, result);
        path.pop_back();
    }
}

/** @brief 求所有和为 target 的组合，可重复使用元素。 @param candidates 候选数组。 @param target 目标和。 @return 所有可行组合。 @complexity 指数级 @throws 若候选中含非正数则抛出 std::invalid_argument。 */
std::vector<std::vector<int>> combination_sum(std::vector<int> candidates, int target) {
    for (int value : candidates) {
        if (value <= 0) {
            throw std::invalid_argument("combination_sum 要求候选值均为正数");
        }
    }
    std::sort(candidates.begin(), candidates.end());
    std::vector<std::vector<int>> result;
    std::vector<int> path;
    combination_sum_impl(candidates, 0, target, path, result);
    return result;
}

/** @brief 构造 N 皇后棋盘。 @param queens queens[r] 表示第 r 行皇后所在列。 @return 对应棋盘表示。 @complexity O(n^2) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::vector<std::string> build_n_queens_board(const std::vector<int>& queens) {
    const int n = static_cast<int>(queens.size());
    std::vector<std::string> board(static_cast<std::size_t>(n), std::string(static_cast<std::size_t>(n), '.'));
    for (int row = 0; row < n; ++row) {
        board[static_cast<std::size_t>(row)][static_cast<std::size_t>(queens[static_cast<std::size_t>(row)])] = 'Q';
    }
    return board;
}

/** @brief N 皇后递归实现。 @param row 当前行。 @param n 棋盘大小。 @param queens 每行放置列号。 @param columns 列占用。 @param diag1 主对角线占用。 @param diag2 副对角线占用。 @param result 结果棋盘集。 @return 无。 @complexity 近似 O(n!) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
void solve_n_queens_impl(int row, int n, std::vector<int>& queens, std::vector<bool>& columns, std::vector<bool>& diag1,
                         std::vector<bool>& diag2, std::vector<std::vector<std::string>>& result) {
    if (row == n) {
        result.push_back(build_n_queens_board(queens));
        return;
    }

    for (int col = 0; col < n; ++col) {
        const int d1 = row - col + n - 1;
        const int d2 = row + col;
        if (columns[static_cast<std::size_t>(col)] || diag1[static_cast<std::size_t>(d1)] || diag2[static_cast<std::size_t>(d2)]) {
            continue;
        }

        columns[static_cast<std::size_t>(col)] = true;
        diag1[static_cast<std::size_t>(d1)] = true;
        diag2[static_cast<std::size_t>(d2)] = true;
        queens[static_cast<std::size_t>(row)] = col;

        solve_n_queens_impl(row + 1, n, queens, columns, diag1, diag2, result);

        columns[static_cast<std::size_t>(col)] = false;
        diag1[static_cast<std::size_t>(d1)] = false;
        diag2[static_cast<std::size_t>(d2)] = false;
    }
}

/** @brief 求解 N 皇后所有布局。 @param n 棋盘大小。 @return 所有解对应的棋盘。 @complexity 近似 O(n!) @throws 若 n 为负则抛出 std::invalid_argument。 */
std::vector<std::vector<std::string>> solve_n_queens(int n) {
    if (n < 0) {
        throw std::invalid_argument("solve_n_queens 的 n 不能为负");
    }
    std::vector<std::vector<std::string>> result;
    if (n == 0) {
        result.push_back({});
        return result;
    }
    std::vector<int> queens(static_cast<std::size_t>(n), -1);
    std::vector<bool> columns(static_cast<std::size_t>(n), false);
    std::vector<bool> diag1(static_cast<std::size_t>(2 * n - 1), false);
    std::vector<bool> diag2(static_cast<std::size_t>(2 * n - 1), false);
    solve_n_queens_impl(0, n, queens, columns, diag1, diag2, result);
    return result;
}

/** @brief 判断在数独中某数字放置是否合法。 @param board 棋盘。 @param row 行号。 @param col 列号。 @param digit 字符数字。 @return 若合法返回 true。 @complexity O(1) @throws 若棋盘尺寸非法可能产生未定义行为。 */
bool is_valid_sudoku_placement(const std::vector<std::vector<char>>& board, int row, int col, char digit) {
    for (int i = 0; i < 9; ++i) {
        if (board[static_cast<std::size_t>(row)][static_cast<std::size_t>(i)] == digit) {
            return false;
        }
        if (board[static_cast<std::size_t>(i)][static_cast<std::size_t>(col)] == digit) {
            return false;
        }
    }
    const int start_row = row / 3 * 3;
    const int start_col = col / 3 * 3;
    for (int r = start_row; r < start_row + 3; ++r) {
        for (int c = start_col; c < start_col + 3; ++c) {
            if (board[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] == digit) {
                return false;
            }
        }
    }
    return true;
}

/** @brief 数独求解递归实现。 @param board 棋盘。 @return 若成功求解返回 true。 @complexity 指数级 @throws 若棋盘尺寸非法可能产生未定义行为。 */
bool solve_sudoku_impl(std::vector<std::vector<char>>& board) {
    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 9; ++col) {
            if (board[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] != '.') {
                continue;
            }

            for (char digit = '1'; digit <= '9'; ++digit) {
                if (!is_valid_sudoku_placement(board, row, col, digit)) {
                    continue;
                }

                board[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] = digit;
                // 为什么这样做：回溯的核心是“先假设一个选择成立”，再递归验证，失败则撤销。
                if (solve_sudoku_impl(board)) {
                    return true;
                }
                board[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] = '.';
            }
            return false;
        }
    }
    return true;
}

/** @brief 求解数独。 @param board 9x9 棋盘，空位用 '.' 表示。 @return 求解后的棋盘。 @complexity 指数级 @throws 若棋盘尺寸非法或无解则抛出 std::invalid_argument / std::runtime_error。 */
std::vector<std::vector<char>> solve_sudoku(std::vector<std::vector<char>> board) {
    if (board.size() != 9) {
        throw std::invalid_argument("solve_sudoku 要求 9x9 棋盘");
    }
    for (const auto& row : board) {
        if (row.size() != 9) {
            throw std::invalid_argument("solve_sudoku 要求 9x9 棋盘");
        }
    }
    if (!solve_sudoku_impl(board)) {
        throw std::runtime_error("给定数独无解");
    }
    return board;
}

/** @brief 将数独棋盘格式化打印。 @param board 棋盘。 @return 字符串表示。 @complexity O(81) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::string sudoku_to_string(const std::vector<std::vector<char>>& board) {
    std::ostringstream out;
    for (const auto& row : board) {
        for (char ch : row) {
            out << ch << ' ';
        }
        out << '\n';
    }
    return out.str();
}

/** @brief 比较不同回溯问题的运行耗时。 @param values 示例数组。 @return 无。 @complexity 取决于被测算法规模。 @throws 传播内部异常。 */
void benchmark_backtracking(const std::vector<int>& values) {
    using Clock = std::chrono::steady_clock;
    auto measure = [&](const std::string& name, const std::function<void()>& fn) {
        const auto begin = Clock::now();
        fn();
        const auto end = Clock::now();
        std::cout << name << ": "
                  << std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count()
                  << " us\n";
    };

    measure("subsets", [&]() { (void)generate_subsets(values); });
    measure("permutations", [&]() { (void)generate_permutations(values); });
    measure("n_queens(n=8)", [&]() { (void)solve_n_queens(8); });
}

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity 取决于测试规模。 @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 子集、组合、排列、组合总和、N 皇后、数独\n";
    const std::vector<int> values{1, 2, 3};
    std::cout << "subsets = " << matrix_to_string(generate_subsets(values)) << "\n";
    std::cout << "combinations(k=2) = " << matrix_to_string(generate_combinations(values, 2)) << "\n";
    std::cout << "permutations = " << matrix_to_string(generate_permutations(values)) << "\n";
    std::cout << "combination_sum([2,3,6,7], 7) = " << matrix_to_string(combination_sum({2, 3, 6, 7}, 7)) << "\n";

    const auto queens = solve_n_queens(4);
    std::cout << "4 皇后解数 = " << queens.size() << "\n";
    std::cout << "4 皇后前两个解 = " << string_matrix_to_string({queens[0], queens[1]}) << "\n";

    const std::vector<std::vector<char>> sudoku{
        {'5', '3', '.', '.', '7', '.', '.', '.', '.'},
        {'6', '.', '.', '1', '9', '5', '.', '.', '.'},
        {'.', '9', '8', '.', '.', '.', '.', '6', '.'},
        {'8', '.', '.', '.', '6', '.', '.', '.', '3'},
        {'4', '.', '.', '8', '.', '3', '.', '.', '1'},
        {'7', '.', '.', '.', '2', '.', '.', '.', '6'},
        {'.', '6', '.', '.', '.', '.', '2', '8', '.'},
        {'.', '.', '.', '4', '1', '9', '.', '.', '5'},
        {'.', '.', '.', '.', '8', '.', '.', '7', '9'}};
    std::cout << "求解后的数独:\n" << sudoku_to_string(solve_sudoku(sudoku));
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity 取决于测试规模。 @throws 不主动抛出异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 空数组、非法参数、小规模棋盘\n";
    std::cout << "subsets(empty) = " << matrix_to_string(generate_subsets({})) << "\n";
    std::cout << "permutations(empty) = " << matrix_to_string(generate_permutations({})) << "\n";
    std::cout << "n_queens(1) 解数 = " << solve_n_queens(1).size() << "\n";
    std::cout << "n_queens(0) 解数 = " << solve_n_queens(0).size() << "\n";

    try {
        (void)generate_combinations({1, 2, 3}, 5);
    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << "\n";
    }
}

/** @brief 运行性能测试。 @param 无。 @return 无。 @complexity 取决于测试规模。 @throws 传播内部异常。 */
void run_performance_tests() {
    std::cout << "\n[性能测试] 不同回溯问题耗时对比\n";
    benchmark_backtracking({1, 2, 3, 4, 5, 6, 7, 8});
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity 取决于测试规模。 @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== 回溯算法参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_performance_tests();
    std::cout << "===== 回溯算法参考实现测试结束 =====\n";
    return 0;
}