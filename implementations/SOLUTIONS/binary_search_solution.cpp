#include <chrono>
#include <cmath>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

/**
 * @file binary_search_solution.cpp
 * @brief 二分查找完整参考实现。
 *
 * 复杂度总览表：
 * | 算法 / 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | binary_search_iterative | O(log n) | 每轮排除一半区间 |
 * | binary_search_recursive | O(log n) | 递归版精确查找 |
 * | lower_bound_index | O(log n) | 找第一个 >= target |
 * | upper_bound_index | O(log n) | 找第一个 > target |
 * | first_occurrence / last_occurrence | O(log n) | 基于边界二分 |
 * | last_less_equal / last_less_than | O(log n) | 另一侧边界二分 |
 * | binary_search_on_answer | O(log R) | 在答案空间上二分 |
 * | integer_sqrt_floor | O(log x) | 二分整数平方根 |
 */

/** @brief 将整数数组格式化为字符串。 @param values 数组。 @return 格式化结果。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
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

/** @brief 校验数组是否非降序。 @param values 数组。 @return 若有序则返回 true。 @complexity O(n) @throws 不抛出异常。 */
bool is_sorted_non_decreasing(const std::vector<int>& values) {
    for (std::size_t i = 1; i < values.size(); ++i) {
        if (values[i - 1] > values[i]) {
            return false;
        }
    }
    return true;
}

/** @brief 迭代版二分查找精确值。 @param values 有序数组。 @param target 目标值。 @return 找到则返回下标，否则返回 -1。 @complexity O(log n) @throws 若数组无序则抛出 std::invalid_argument。 */
int binary_search_iterative(const std::vector<int>& values, int target) {
    if (!is_sorted_non_decreasing(values)) {
        throw std::invalid_argument("binary_search_iterative 要求输入数组有序");
    }
    int left = 0;
    int right = static_cast<int>(values.size()) - 1;
    while (left <= right) {
        const int mid = left + (right - left) / 2;
        // 为什么这样做：mid 的写法避免 left + right 直接相加时潜在溢出。
        if (values[static_cast<std::size_t>(mid)] == target) {
            return mid;
        }
        if (values[static_cast<std::size_t>(mid)] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    // 时间复杂度：O(log n)，因为每轮都会把候选区间缩小到原来的一半左右。
    return -1;
}

/** @brief 递归版二分查找内部实现。 @param values 有序数组。 @param left 左边界。 @param right 右边界。 @param target 目标值。 @return 下标或 -1。 @complexity O(log n) @throws 不抛出异常。 */
int binary_search_recursive_impl(const std::vector<int>& values, int left, int right, int target) {
    if (left > right) {
        return -1;
    }
    const int mid = left + (right - left) / 2;
    if (values[static_cast<std::size_t>(mid)] == target) {
        return mid;
    }
    if (values[static_cast<std::size_t>(mid)] < target) {
        return binary_search_recursive_impl(values, mid + 1, right, target);
    }
    return binary_search_recursive_impl(values, left, mid - 1, target);
}

/** @brief 递归版二分查找精确值。 @param values 有序数组。 @param target 目标值。 @return 找到则返回下标，否则返回 -1。 @complexity O(log n) @throws 若数组无序则抛出 std::invalid_argument。 */
int binary_search_recursive(const std::vector<int>& values, int target) {
    if (!is_sorted_non_decreasing(values)) {
        throw std::invalid_argument("binary_search_recursive 要求输入数组有序");
    }
    return binary_search_recursive_impl(values, 0, static_cast<int>(values.size()) - 1, target);
}

/** @brief 找到第一个大于等于 target 的位置。 @param values 有序数组。 @param target 目标值。 @return 下标；若不存在则返回 values.size()。 @complexity O(log n) @throws 若数组无序则抛出 std::invalid_argument。 */
int lower_bound_index(const std::vector<int>& values, int target) {
    if (!is_sorted_non_decreasing(values)) {
        throw std::invalid_argument("lower_bound_index 要求输入数组有序");
    }
    int left = 0;
    int right = static_cast<int>(values.size());
    while (left < right) {
        const int mid = left + (right - left) / 2;
        if (values[static_cast<std::size_t>(mid)] < target) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return left;
}

/** @brief 找到第一个大于 target 的位置。 @param values 有序数组。 @param target 目标值。 @return 下标；若不存在则返回 values.size()。 @complexity O(log n) @throws 若数组无序则抛出 std::invalid_argument。 */
int upper_bound_index(const std::vector<int>& values, int target) {
    if (!is_sorted_non_decreasing(values)) {
        throw std::invalid_argument("upper_bound_index 要求输入数组有序");
    }
    int left = 0;
    int right = static_cast<int>(values.size());
    while (left < right) {
        const int mid = left + (right - left) / 2;
        if (values[static_cast<std::size_t>(mid)] <= target) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return left;
}

/** @brief 找到目标值第一次出现的位置。 @param values 有序数组。 @param target 目标值。 @return 首次出现下标；不存在返回 -1。 @complexity O(log n) @throws 若数组无序则抛出 std::invalid_argument。 */
int first_occurrence(const std::vector<int>& values, int target) {
    const int pos = lower_bound_index(values, target);
    return (pos < static_cast<int>(values.size()) && values[static_cast<std::size_t>(pos)] == target) ? pos : -1;
}

/** @brief 找到目标值最后一次出现的位置。 @param values 有序数组。 @param target 目标值。 @return 最后出现下标；不存在返回 -1。 @complexity O(log n) @throws 若数组无序则抛出 std::invalid_argument。 */
int last_occurrence(const std::vector<int>& values, int target) {
    const int pos = upper_bound_index(values, target) - 1;
    return (pos >= 0 && values[static_cast<std::size_t>(pos)] == target) ? pos : -1;
}

/** @brief 找到最后一个小于等于 target 的位置。 @param values 有序数组。 @param target 目标值。 @return 下标；不存在返回 -1。 @complexity O(log n) @throws 若数组无序则抛出 std::invalid_argument。 */
int last_less_equal(const std::vector<int>& values, int target) {
    return upper_bound_index(values, target) - 1;
}

/** @brief 找到最后一个小于 target 的位置。 @param values 有序数组。 @param target 目标值。 @return 下标；不存在返回 -1。 @complexity O(log n) @throws 若数组无序则抛出 std::invalid_argument。 */
int last_less_than(const std::vector<int>& values, int target) {
    return lower_bound_index(values, target) - 1;
}

/** @brief 在单调布尔谓词上做“答案二分”。 @param left 搜索左边界。 @param right 搜索右边界。 @param predicate 单调谓词，满足从某点开始恒为 true。 @return 最小满足 predicate(mid) 为 true 的值；若不存在则返回 right+1。 @complexity O(log R) @throws 不抛出异常。 */
long long binary_search_on_answer(long long left, long long right, const std::function<bool(long long)>& predicate) {
    long long answer = right + 1;
    while (left <= right) {
        const long long mid = left + (right - left) / 2;
        // 为什么这样做：只要谓词具有单调性，就能把“找答案”转成“找真假分界点”。
        if (predicate(mid)) {
            answer = mid;
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    // 时间复杂度：O(log R)，其中 R 表示搜索区间长度。
    return answer;
}

/** @brief 计算非负整数 x 的平方根下取整（安全实现）。 @param x 非负整数。 @return floor(sqrt(x))。 @complexity O(log x) @throws 若 x 为负则抛出 std::invalid_argument。 */
long long integer_sqrt_floor_safe(long long x) {
    if (x < 0) {
        throw std::invalid_argument("平方根输入不能为负数");
    }
    long long left = 0;
    long long right = x;
    long long answer = 0;
    while (left <= right) {
        const long long mid = left + (right - left) / 2;
        if (mid == 0 || mid <= x / mid) {
            answer = mid;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return answer;
}

/** @brief 比较多种二分相关函数性能。 @param values 有序数组。 @param target 目标值。 @return 无。 @complexity 取决于被测函数总耗时。 @throws 传播内部异常。 */
void benchmark_searches(const std::vector<int>& values, int target) {
    using Clock = std::chrono::steady_clock;
    auto measure = [&](const std::string& name, const std::function<void()>& fn) {
        const auto begin = Clock::now();
        fn();
        const auto end = Clock::now();
        std::cout << name << ": "
                  << std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count()
                  << " us\n";
    };
    measure("iterative", [&]() { (void)binary_search_iterative(values, target); });
    measure("recursive", [&]() { (void)binary_search_recursive(values, target); });
    measure("lower_bound", [&]() { (void)lower_bound_index(values, target); });
    measure("upper_bound", [&]() { (void)upper_bound_index(values, target); });
}

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity 取决于测试数据规模与函数总耗时。 @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 精确查找与边界查找\n";
    const std::vector<int> values{1, 2, 2, 2, 4, 6, 8, 10};
    std::cout << "values = " << vector_to_string(values) << "\n";
    std::cout << "iterative search 6 = " << binary_search_iterative(values, 6) << "\n";
    std::cout << "recursive search 4 = " << binary_search_recursive(values, 4) << "\n";
    std::cout << "lower_bound 2 = " << lower_bound_index(values, 2) << "\n";
    std::cout << "upper_bound 2 = " << upper_bound_index(values, 2) << "\n";
    std::cout << "first_occurrence 2 = " << first_occurrence(values, 2) << "\n";
    std::cout << "last_occurrence 2 = " << last_occurrence(values, 2) << "\n";
    std::cout << "last_less_equal 5 = " << last_less_equal(values, 5) << "\n";
    std::cout << "last_less_than 5 = " << last_less_than(values, 5) << "\n";
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity 取决于测试数据规模与函数总耗时。 @throws 传播内部异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 空数组、单元素、缺失目标、答案二分\n";
    const std::vector<int> empty;
    std::cout << "空数组查找 7 = " << binary_search_iterative(empty, 7) << "\n";
    const std::vector<int> single{42};
    std::cout << "单元素查找 42 = " << binary_search_iterative(single, 42) << "\n";
    std::cout << "单元素查找 7 = " << binary_search_iterative(single, 7) << "\n";

    const long long smallest_x = binary_search_on_answer(0, 100, [](long long x) { return x * x >= 30; });
    std::cout << "最小满足 x^2 >= 30 的 x = " << smallest_x << "\n";
    std::cout << "floor(sqrt(30)) = " << integer_sqrt_floor_safe(30) << "\n";
}

/** @brief 运行异常与性能测试。 @param 无。 @return 无。 @complexity 取决于测试数据规模与函数总耗时。 @throws 不主动抛出，内部异常被捕获。 */
void run_exception_and_performance_tests() {
    std::cout << "\n[异常与性能测试] 无序数组与计时\n";
    try {
        const std::vector<int> unsorted{3, 1, 2};
        (void)binary_search_iterative(unsorted, 1);
    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << "\n";
    }

    std::vector<int> large;
    for (int i = 0; i < 200000; ++i) {
        large.push_back(i * 2);
    }
    benchmark_searches(large, 199998);
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity 取决于测试规模与函数总耗时。 @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== 二分查找参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_and_performance_tests();
    std::cout << "===== 二分查找参考实现测试结束 =====\n";
    return 0;
}