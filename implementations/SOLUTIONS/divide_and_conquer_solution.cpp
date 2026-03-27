#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

/**
 * @file divide_and_conquer_solution.cpp
 * @brief 分治算法完整参考实现。
 *
 * 复杂度总览表：
 * | 算法 / 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | merge_sort | O(n log n) | 递归二分 + 线性归并 |
 * | quick_sort_lomuto | 平均 O(n log n)，最坏 O(n^2) | 以划分为核心 |
 * | quick_select_kth_smallest | 平均 O(n)，最坏 O(n^2) | 每轮只进入一侧 |
 * | max_subarray_divide_conquer | O(n log n) | 左半、右半、跨中点三种情况 |
 * | count_inversions | O(n log n) | 归并时统计跨区间逆序对 |
 * | closest_pair_of_points | O(n log n) | 分治 + 中间条带剪枝 |
 * | benchmark_sorts | 取决于被测算法 | 用于性能对比 |
 */

struct Point {
    double x{};
    double y{};
};

/** @brief 将整数数组格式化为字符串。 @param values 整数数组。 @return 格式化后的字符串。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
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

/** @brief 将点集格式化为字符串。 @param points 点集。 @return 字符串表示。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::string points_to_string(const std::vector<Point>& points) {
    std::ostringstream out;
    out << "[";
    for (std::size_t i = 0; i < points.size(); ++i) {
        out << "(" << points[i].x << ", " << points[i].y << ")";
        if (i + 1 < points.size()) {
            out << ", ";
        }
    }
    out << "]";
    return out.str();
}

/** @brief 检查数组是否非降序。 @param values 数组。 @return 若非降序则返回 true。 @complexity O(n) @throws 不抛出异常。 */
bool is_sorted_non_decreasing(const std::vector<int>& values) {
    for (std::size_t i = 1; i < values.size(); ++i) {
        if (values[i - 1] > values[i]) {
            return false;
        }
    }
    return true;
}

/** @brief 归并两个有序区间。 @param values 原数组。 @param left 左端点。 @param mid 中点。 @param right 右端点。 @param buffer 辅助数组。 @return 无。 @complexity O(right-left+1) @throws 可能因越界使用导致未定义行为，要求参数合法。 */
void merge_ranges(std::vector<int>& values, int left, int mid, int right, std::vector<int>& buffer) {
    int i = left;
    int j = mid + 1;
    int k = left;

    // 为什么这样做：左右两段已经分别有序，归并时只需像拉拉链一样线性挑选较小者。
    while (i <= mid && j <= right) {
        if (values[static_cast<std::size_t>(i)] <= values[static_cast<std::size_t>(j)]) {
            buffer[static_cast<std::size_t>(k++)] = values[static_cast<std::size_t>(i++)];
        } else {
            buffer[static_cast<std::size_t>(k++)] = values[static_cast<std::size_t>(j++)];
        }
    }

    while (i <= mid) {
        buffer[static_cast<std::size_t>(k++)] = values[static_cast<std::size_t>(i++)];
    }
    while (j <= right) {
        buffer[static_cast<std::size_t>(k++)] = values[static_cast<std::size_t>(j++)];
    }

    for (int index = left; index <= right; ++index) {
        values[static_cast<std::size_t>(index)] = buffer[static_cast<std::size_t>(index)];
    }
    // 时间复杂度：O(right-left+1)，因为每个元素只被扫描和写回常数次。
}

/** @brief 归并排序递归实现。 @param values 数组。 @param left 左端点。 @param right 右端点。 @param buffer 辅助数组。 @return 无。 @complexity O(n log n) @throws 参数非法时可能产生未定义行为，要求区间合法。 */
void merge_sort_impl(std::vector<int>& values, int left, int right, std::vector<int>& buffer) {
    if (left >= right) {
        return;
    }
    const int mid = left + (right - left) / 2;
    merge_sort_impl(values, left, mid, buffer);
    merge_sort_impl(values, mid + 1, right, buffer);
    merge_ranges(values, left, mid, right, buffer);
}

/** @brief 归并排序。 @param values 待排序数组。 @return 排序后的新数组。 @complexity O(n log n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::vector<int> merge_sort(std::vector<int> values) {
    if (values.empty()) {
        return values;
    }
    std::vector<int> buffer(values.size());
    merge_sort_impl(values, 0, static_cast<int>(values.size()) - 1, buffer);
    return values;
}

/** @brief 使用 Lomuto 划分法进行一次 partition。 @param values 数组。 @param left 左端点。 @param right 右端点。 @return 枢轴最终位置。 @complexity O(right-left+1) @throws 参数非法时可能产生未定义行为。 */
int partition_lomuto(std::vector<int>& values, int left, int right) {
    const int pivot = values[static_cast<std::size_t>(right)];
    int store = left;
    for (int i = left; i < right; ++i) {
        // 为什么这样做：把所有 <= pivot 的元素交换到前面，最终 pivot 落在正确排名位置上。
        if (values[static_cast<std::size_t>(i)] <= pivot) {
            std::swap(values[static_cast<std::size_t>(store)], values[static_cast<std::size_t>(i)]);
            ++store;
        }
    }
    std::swap(values[static_cast<std::size_t>(store)], values[static_cast<std::size_t>(right)]);
    return store;
}

/** @brief 快速排序递归实现。 @param values 数组。 @param left 左端点。 @param right 右端点。 @return 无。 @complexity 平均 O(n log n)，最坏 O(n^2) @throws 参数非法时可能产生未定义行为。 */
void quick_sort_lomuto_impl(std::vector<int>& values, int left, int right) {
    if (left >= right) {
        return;
    }
    const int pivot_index = partition_lomuto(values, left, right);
    quick_sort_lomuto_impl(values, left, pivot_index - 1);
    quick_sort_lomuto_impl(values, pivot_index + 1, right);
}

/** @brief 快速排序。 @param values 待排序数组。 @return 排序后的新数组。 @complexity 平均 O(n log n)，最坏 O(n^2) @throws 不抛出异常。 */
std::vector<int> quick_sort_lomuto(std::vector<int> values) {
    if (!values.empty()) {
        quick_sort_lomuto_impl(values, 0, static_cast<int>(values.size()) - 1);
    }
    return values;
}

/** @brief Quick Select 递归实现，寻找第 k 小元素。 @param values 数组。 @param left 左端点。 @param right 右端点。 @param k 第 k 小的 0-based 下标。 @return 第 k 小元素。 @complexity 平均 O(n)，最坏 O(n^2) @throws 若区间非法则可能抛出 std::out_of_range。 */
int quick_select_impl(std::vector<int>& values, int left, int right, int k) {
    if (left == right) {
        return values[static_cast<std::size_t>(left)];
    }
    const int pivot_index = partition_lomuto(values, left, right);
    if (pivot_index == k) {
        return values[static_cast<std::size_t>(pivot_index)];
    }
    if (k < pivot_index) {
        return quick_select_impl(values, left, pivot_index - 1, k);
    }
    return quick_select_impl(values, pivot_index + 1, right, k);
}

/** @brief 找到第 k 小元素。 @param values 数组。 @param kth_one_based 第 k 小，1-based。 @return 第 k 小元素值。 @complexity 平均 O(n)，最坏 O(n^2) @throws 若 k 不合法则抛出 std::out_of_range。 */
int quick_select_kth_smallest(std::vector<int> values, int kth_one_based) {
    if (kth_one_based <= 0 || kth_one_based > static_cast<int>(values.size())) {
        throw std::out_of_range("quick_select_kth_smallest 的 k 超出范围");
    }
    return quick_select_impl(values, 0, static_cast<int>(values.size()) - 1, kth_one_based - 1);
}

/** @brief 计算跨中点的最大子数组和。 @param values 数组。 @param left 左端点。 @param mid 中点。 @param right 右端点。 @return 跨中点最大和。 @complexity O(right-left+1) @throws 参数非法时可能产生未定义行为。 */
int max_crossing_sum(const std::vector<int>& values, int left, int mid, int right) {
    int left_best = std::numeric_limits<int>::min();
    int sum = 0;
    for (int i = mid; i >= left; --i) {
        sum += values[static_cast<std::size_t>(i)];
        left_best = std::max(left_best, sum);
    }

    int right_best = std::numeric_limits<int>::min();
    sum = 0;
    for (int i = mid + 1; i <= right; ++i) {
        sum += values[static_cast<std::size_t>(i)];
        right_best = std::max(right_best, sum);
    }

    // 为什么这样做：跨中点的最优解一定由“左侧以 mid 结尾的最优后缀”与“右侧以 mid+1 开始的最优前缀”组成。
    return left_best + right_best;
}

/** @brief 分治法求最大子数组和。 @param values 数组。 @param left 左端点。 @param right 右端点。 @return 区间内最大子数组和。 @complexity O(n log n) @throws 若区间非法可能产生未定义行为。 */
int max_subarray_divide_conquer_impl(const std::vector<int>& values, int left, int right) {
    if (left == right) {
        return values[static_cast<std::size_t>(left)];
    }
    const int mid = left + (right - left) / 2;
    const int left_best = max_subarray_divide_conquer_impl(values, left, mid);
    const int right_best = max_subarray_divide_conquer_impl(values, mid + 1, right);
    const int cross_best = max_crossing_sum(values, left, mid, right);
    return std::max({left_best, right_best, cross_best});
}

/** @brief 分治法求最大子数组和。 @param values 数组。 @return 最大子数组和；空数组返回 0。 @complexity O(n log n) @throws 不抛出异常。 */
int max_subarray_divide_conquer(const std::vector<int>& values) {
    if (values.empty()) {
        return 0;
    }
    return max_subarray_divide_conquer_impl(values, 0, static_cast<int>(values.size()) - 1);
}

/** @brief 归并统计逆序对。 @param values 数组。 @param left 左端点。 @param mid 中点。 @param right 右端点。 @param buffer 辅助数组。 @return 当前跨区间逆序对数量。 @complexity O(right-left+1) @throws 参数非法时可能产生未定义行为。 */
long long merge_and_count(std::vector<int>& values, int left, int mid, int right, std::vector<int>& buffer) {
    int i = left;
    int j = mid + 1;
    int k = left;
    long long inversions = 0;

    while (i <= mid && j <= right) {
        if (values[static_cast<std::size_t>(i)] <= values[static_cast<std::size_t>(j)]) {
            buffer[static_cast<std::size_t>(k++)] = values[static_cast<std::size_t>(i++)];
        } else {
            buffer[static_cast<std::size_t>(k++)] = values[static_cast<std::size_t>(j++)];
            // 为什么这样做：左半剩余元素都比 values[j] 大，因此一次性形成 mid-i+1 个逆序对。
            inversions += mid - i + 1;
        }
    }
    while (i <= mid) {
        buffer[static_cast<std::size_t>(k++)] = values[static_cast<std::size_t>(i++)];
    }
    while (j <= right) {
        buffer[static_cast<std::size_t>(k++)] = values[static_cast<std::size_t>(j++)];
    }
    for (int index = left; index <= right; ++index) {
        values[static_cast<std::size_t>(index)] = buffer[static_cast<std::size_t>(index)];
    }
    return inversions;
}

/** @brief 分治统计逆序对递归实现。 @param values 数组。 @param left 左端点。 @param right 右端点。 @param buffer 辅助数组。 @return 区间逆序对数量。 @complexity O(n log n) @throws 参数非法时可能产生未定义行为。 */
long long count_inversions_impl(std::vector<int>& values, int left, int right, std::vector<int>& buffer) {
    if (left >= right) {
        return 0;
    }
    const int mid = left + (right - left) / 2;
    long long result = 0;
    result += count_inversions_impl(values, left, mid, buffer);
    result += count_inversions_impl(values, mid + 1, right, buffer);
    result += merge_and_count(values, left, mid, right, buffer);
    // 时间复杂度：O(n log n)，因为统计过程附着在归并排序上，每层总工作 O(n)。
    return result;
}

/** @brief 统计逆序对数量。 @param values 数组。 @return 逆序对总数。 @complexity O(n log n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
long long count_inversions(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<int> buffer(values.size());
    return count_inversions_impl(values, 0, static_cast<int>(values.size()) - 1, buffer);
}

/** @brief 计算两点欧氏距离。 @param a 点 a。 @param b 点 b。 @return 两点距离。 @complexity O(1) @throws 不抛出异常。 */
double point_distance(const Point& a, const Point& b) {
    const double dx = a.x - b.x;
    const double dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

/** @brief 暴力求解小区间最近点对。 @param points 点集。 @param left 左端点。 @param right 右端点。 @return 最近距离。 @complexity O((right-left+1)^2) @throws 参数非法时可能产生未定义行为。 */
double brute_force_closest_pair(const std::vector<Point>& points, int left, int right) {
    double answer = std::numeric_limits<double>::infinity();
    for (int i = left; i <= right; ++i) {
        for (int j = i + 1; j <= right; ++j) {
            answer = std::min(answer, point_distance(points[static_cast<std::size_t>(i)], points[static_cast<std::size_t>(j)]));
        }
    }
    return answer;
}

/** @brief 最近点对分治实现。 @param points_by_x 按 x 排序的点集。 @param left 左端点。 @param right 右端点。 @return 最近点对距离。 @complexity O(n log n) @throws 参数非法时可能产生未定义行为。 */
double closest_pair_impl(const std::vector<Point>& points_by_x, int left, int right) {
    if (right - left <= 3) {
        return brute_force_closest_pair(points_by_x, left, right);
    }

    const int mid = left + (right - left) / 2;
    const double mid_x = points_by_x[static_cast<std::size_t>(mid)].x;
    const double left_best = closest_pair_impl(points_by_x, left, mid);
    const double right_best = closest_pair_impl(points_by_x, mid + 1, right);
    double best = std::min(left_best, right_best);

    std::vector<Point> strip;
    for (int i = left; i <= right; ++i) {
        if (std::abs(points_by_x[static_cast<std::size_t>(i)].x - mid_x) < best) {
            strip.push_back(points_by_x[static_cast<std::size_t>(i)]);
        }
    }
    std::sort(strip.begin(), strip.end(), [](const Point& a, const Point& b) { return a.y < b.y; });

    for (std::size_t i = 0; i < strip.size(); ++i) {
        for (std::size_t j = i + 1; j < strip.size() && strip[j].y - strip[i].y < best; ++j) {
            best = std::min(best, point_distance(strip[i], strip[j]));
        }
    }

    // 为什么这样做：中间条带内按 y 排序后，每个点只需检查常数个后继点，避免退化成平方级。
    return best;
}

/** @brief 求最近点对距离。 @param points 点集。 @return 最近点对距离；少于 2 个点时返回正无穷。 @complexity O(n log n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
double closest_pair_of_points(std::vector<Point> points) {
    if (points.size() < 2) {
        return std::numeric_limits<double>::infinity();
    }
    std::sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
        if (a.x != b.x) {
            return a.x < b.x;
        }
        return a.y < b.y;
    });
    return closest_pair_impl(points, 0, static_cast<int>(points.size()) - 1);
}

/** @brief 比较不同排序算法性能。 @param values 输入数组。 @return 无。 @complexity 取决于被测函数耗时。 @throws 传播内部异常。 */
void benchmark_sorts(const std::vector<int>& values) {
    using Clock = std::chrono::steady_clock;
    auto measure = [&](const std::string& name, const auto& fn) {
        const auto begin = Clock::now();
        const auto result = fn();
        const auto end = Clock::now();
        std::cout << name << ": "
                  << std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count()
                  << " us, sorted=" << (is_sorted_non_decreasing(result) ? "true" : "false") << "\n";
    };

    measure("merge_sort", [&]() { return merge_sort(values); });
    measure("quick_sort_lomuto", [&]() { return quick_sort_lomuto(values); });
    measure("std::sort", [&]() {
        std::vector<int> copy = values;
        std::sort(copy.begin(), copy.end());
        return copy;
    });
}

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity 取决于测试数据规模。 @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 归并排序、快速排序、选择、最大子数组、逆序对、最近点对\n";
    const std::vector<int> values{9, 3, 7, 1, 8, 2, 6, 5, 4};
    std::cout << "原数组 = " << vector_to_string(values) << "\n";
    std::cout << "merge_sort = " << vector_to_string(merge_sort(values)) << "\n";
    std::cout << "quick_sort_lomuto = " << vector_to_string(quick_sort_lomuto(values)) << "\n";
    std::cout << "第 4 小元素 = " << quick_select_kth_smallest(values, 4) << "\n";

    const std::vector<int> max_subarray_input{-2, 1, -3, 4, -1, 2, 1, -5, 4};
    std::cout << "最大子数组和 = " << max_subarray_divide_conquer(max_subarray_input) << "\n";

    const std::vector<int> inversion_input{2, 4, 1, 3, 5};
    std::cout << "逆序对数量 = " << count_inversions(inversion_input) << "\n";

    const std::vector<Point> points{{2, 3}, {12, 30}, {40, 50}, {5, 1}, {12, 10}, {3, 4}};
    std::cout << "点集 = " << points_to_string(points) << "\n";
    std::cout << "最近点对距离 = " << closest_pair_of_points(points) << "\n";
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity 取决于测试数据规模。 @throws 传播内部异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 空数组、单元素、重复元素、非法 k、极少点集\n";
    std::cout << "merge_sort(empty) = " << vector_to_string(merge_sort({})) << "\n";
    std::cout << "quick_sort(single) = " << vector_to_string(quick_sort_lomuto({42})) << "\n";
    std::cout << "逆序对(重复元素) = " << count_inversions({1, 1, 1, 1}) << "\n";
    std::cout << "最大子数组(全负) = " << max_subarray_divide_conquer({-8, -3, -6, -2, -5, -4}) << "\n";
    std::cout << "最近点对(1 个点) = " << closest_pair_of_points({{0, 0}}) << "\n";

    try {
        (void)quick_select_kth_smallest({1, 2, 3}, 0);
    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << "\n";
    }
}

/** @brief 运行性能测试。 @param 无。 @return 无。 @complexity 取决于测试规模与被测算法耗时。 @throws 传播内部异常。 */
void run_performance_tests() {
    std::cout << "\n[性能测试] merge_sort vs quick_sort_lomuto vs std::sort\n";
    std::vector<int> values(30000);
    std::iota(values.begin(), values.end(), 0);
    std::mt19937 rng(42);
    std::shuffle(values.begin(), values.end(), rng);
    benchmark_sorts(values);
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity 取决于测试规模。 @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== 分治算法参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_performance_tests();
    std::cout << "===== 分治算法参考实现测试结束 =====\n";
    return 0;
}