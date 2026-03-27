#include <algorithm>
#include <chrono>
#include <functional>
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

/**
 * @file sorting_solution.cpp
 * @brief 排序算法完整参考实现。
 *
 * 复杂度总览表：
 * | 算法 / 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | bubble_sort | O(n^2) | 最坏与平均都需大量相邻比较 |
 * | selection_sort | O(n^2) | 每轮在线性扫描中找最小值 |
 * | insertion_sort | O(n^2) | 近乎有序时可接近 O(n) |
 * | merge_sort | O(n log n) | 分治拆分 + 线性归并 |
 * | quick_sort | 平均 O(n log n)，最坏 O(n^2) | 取决于划分是否均衡 |
 * | heap_sort | O(n log n) | 建堆 O(n)，每次取堆顶 O(log n) |
 * | counting_sort | O(n + k) | 适合值域较小的整数 |
 * | is_sorted_non_decreasing | O(n) | 一次线性扫描 |
 */

using IntSorter = std::function<void(std::vector<int>&)>;

/** @brief 将整数数组格式化为字符串。 @param values 待输出数组。 @return 格式化后的字符串。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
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

/** @brief 判断数组是否已按非降序排列。 @param values 待检查数组。 @return 若有序返回 true。 @complexity O(n) @throws 不抛出异常。 */
bool is_sorted_non_decreasing(const std::vector<int>& values) {
    for (std::size_t i = 1; i < values.size(); ++i) {
        // 为什么这样做：只要存在一个逆序对，就能立刻判定整体未排序。
        if (values[i - 1] > values[i]) {
            return false;
        }
    }
    // 时间复杂度：O(n)，因为每个元素最多参与一次与前驱的比较。
    return true;
}

/** @brief 冒泡排序。 @param values 待排序数组。 @return 无。 @complexity O(n^2) @throws 不抛出异常。 */
void bubble_sort(std::vector<int>& values) {
    const int n = static_cast<int>(values.size());
    for (int end = n - 1; end > 0; --end) {
        bool swapped = false;
        for (int i = 0; i < end; ++i) {
            // 为什么这样做：冒泡排序通过相邻交换，把当前轮最大的元素“冒”到末尾。
            if (values[i] > values[i + 1]) {
                std::swap(values[i], values[i + 1]);
                swapped = true;
            }
        }
        // 为什么这样做：若某一轮没有任何交换，说明数组已经有序，可提前结束。
        if (!swapped) {
            break;
        }
    }
    // 时间复杂度：O(n^2)，因为最坏情况下需要执行约 n(n-1)/2 次比较。
}

/** @brief 选择排序。 @param values 待排序数组。 @return 无。 @complexity O(n^2) @throws 不抛出异常。 */
void selection_sort(std::vector<int>& values) {
    const int n = static_cast<int>(values.size());
    for (int i = 0; i < n; ++i) {
        int min_index = i;
        for (int j = i + 1; j < n; ++j) {
            // 为什么这样做：在未排序区间中找到最小元素，把它放到当前前缀末尾。
            if (values[j] < values[min_index]) {
                min_index = j;
            }
        }
        std::swap(values[i], values[min_index]);
    }
    // 时间复杂度：O(n^2)，因为无论数据分布如何，每轮都要完整扫描后缀。
}

/** @brief 插入排序。 @param values 待排序数组。 @return 无。 @complexity 平均/最坏 O(n^2)，最好 O(n) @throws 不抛出异常。 */
void insertion_sort(std::vector<int>& values) {
    for (int i = 1; i < static_cast<int>(values.size()); ++i) {
        const int key = values[i];
        int j = i - 1;
        // 为什么这样做：前缀 [0, i-1] 已有序，只需把新元素插入合适位置。
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            --j;
        }
        values[j + 1] = key;
    }
    // 时间复杂度：O(n^2)，因为逆序数组时每次插入都可能移动整个有序前缀。
}

/** @brief 归并两个有序子区间。 @param values 原数组。 @param left 左边界。 @param mid 中点。 @param right 右边界。 @return 无。 @complexity O(right-left+1) @throws 可能因临时数组分配失败抛出 std::bad_alloc。 */
void merge_ranges(std::vector<int>& values, int left, int mid, int right) {
    std::vector<int> temp;
    temp.reserve(static_cast<std::size_t>(right - left + 1));
    int i = left;
    int j = mid + 1;

    // 为什么这样做：两个子区间已分别有序，双指针线性合并即可得到整体有序结果。
    while (i <= mid && j <= right) {
        if (values[i] <= values[j]) {
            temp.push_back(values[i++]);
        } else {
            temp.push_back(values[j++]);
        }
    }
    while (i <= mid) {
        temp.push_back(values[i++]);
    }
    while (j <= right) {
        temp.push_back(values[j++]);
    }

    for (int k = 0; k < static_cast<int>(temp.size()); ++k) {
        values[left + k] = temp[static_cast<std::size_t>(k)];
    }
}

/** @brief 归并排序递归实现。 @param values 待排序数组。 @param left 左边界。 @param right 右边界。 @return 无。 @complexity O(n log n) @throws 可能因临时数组分配失败抛出 std::bad_alloc。 */
void merge_sort_recursive(std::vector<int>& values, int left, int right) {
    if (left >= right) {
        return;
    }
    const int mid = left + (right - left) / 2;
    merge_sort_recursive(values, left, mid);
    merge_sort_recursive(values, mid + 1, right);
    merge_ranges(values, left, mid, right);
}

/** @brief 归并排序。 @param values 待排序数组。 @return 无。 @complexity O(n log n) @throws 可能因临时数组分配失败抛出 std::bad_alloc。 */
void merge_sort(std::vector<int>& values) {
    if (values.empty()) {
        return;
    }
    merge_sort_recursive(values, 0, static_cast<int>(values.size()) - 1);
    // 时间复杂度：O(n log n)，因为每层归并总代价 O(n)，递归深度约 log n。
}

/** @brief Lomuto 划分。 @param values 待划分数组。 @param left 左边界。 @param right 右边界。 @return 枢轴最终下标。 @complexity O(n) @throws 不抛出异常。 */
int partition_lomuto(std::vector<int>& values, int left, int right) {
    const int pivot = values[right];
    int i = left;
    for (int j = left; j < right; ++j) {
        // 为什么这样做：维护 [left, i-1] 都小于等于 pivot，便于最终放置枢轴。
        if (values[j] <= pivot) {
            std::swap(values[i], values[j]);
            ++i;
        }
    }
    std::swap(values[i], values[right]);
    return i;
}

/** @brief 快速排序递归实现。 @param values 待排序数组。 @param left 左边界。 @param right 右边界。 @return 无。 @complexity 平均 O(n log n)，最坏 O(n^2) @throws 不抛出异常。 */
void quick_sort_recursive(std::vector<int>& values, int left, int right) {
    if (left >= right) {
        return;
    }
    const int pivot_index = partition_lomuto(values, left, right);
    quick_sort_recursive(values, left, pivot_index - 1);
    quick_sort_recursive(values, pivot_index + 1, right);
}

/** @brief 快速排序。 @param values 待排序数组。 @return 无。 @complexity 平均 O(n log n)，最坏 O(n^2) @throws 不抛出异常。 */
void quick_sort(std::vector<int>& values) {
    if (values.empty()) {
        return;
    }
    quick_sort_recursive(values, 0, static_cast<int>(values.size()) - 1);
    // 时间复杂度：平均 O(n log n)，因为平均能近似均匀划分；最坏退化为 O(n^2)。
}

/** @brief 维护大顶堆向下调整。 @param values 堆数组。 @param heap_size 当前堆大小。 @param root 根下标。 @return 无。 @complexity O(log n) @throws 不抛出异常。 */
void heapify_down(std::vector<int>& values, int heap_size, int root) {
    while (true) {
        int largest = root;
        const int left = root * 2 + 1;
        const int right = root * 2 + 2;

        if (left < heap_size && values[left] > values[largest]) {
            largest = left;
        }
        if (right < heap_size && values[right] > values[largest]) {
            largest = right;
        }
        if (largest == root) {
            break;
        }
        // 为什么这样做：把较大的孩子提到上层，保证以 root 为根的子树重新满足堆序。
        std::swap(values[root], values[largest]);
        root = largest;
    }
}

/** @brief 堆排序。 @param values 待排序数组。 @return 无。 @complexity O(n log n) @throws 不抛出异常。 */
void heap_sort(std::vector<int>& values) {
    const int n = static_cast<int>(values.size());
    for (int i = n / 2 - 1; i >= 0; --i) {
        heapify_down(values, n, i);
    }
    for (int end = n - 1; end > 0; --end) {
        std::swap(values[0], values[end]);
        heapify_down(values, end, 0);
    }
    // 时间复杂度：O(n log n)，建堆 O(n)，之后做 n-1 次下滤，每次 O(log n)。
}

/** @brief 计数排序（支持负数）。 @param values 待排序数组。 @return 无。 @complexity O(n + k) @throws 若值域过大可能因内存分配失败抛出 std::bad_alloc。 */
void counting_sort(std::vector<int>& values) {
    if (values.empty()) {
        return;
    }
    const auto [min_it, max_it] = std::minmax_element(values.begin(), values.end());
    const int min_value = *min_it;
    const int max_value = *max_it;
    const std::size_t range = static_cast<std::size_t>(max_value - min_value + 1);

    // 为什么这样做：用“值”直接映射到计数桶，省去比较过程。
    std::vector<int> count(range, 0);
    for (int value : values) {
        ++count[static_cast<std::size_t>(value - min_value)];
    }

    std::size_t index = 0;
    for (std::size_t i = 0; i < count.size(); ++i) {
        while (count[i]-- > 0) {
            values[index++] = static_cast<int>(i) + min_value;
        }
    }
    // 时间复杂度：O(n + k)，因为先统计 n 个元素，再扫描长度为 k 的桶数组。
}

/** @brief 测量排序算法耗时。 @param name 算法名。 @param sorter 排序函数。 @param input 输入数组。 @return 耗时微秒数。 @complexity 取决于排序算法本身。 @throws 传播排序函数的异常。 */
long long benchmark_sort(const std::string& name, const IntSorter& sorter, const std::vector<int>& input) {
    std::vector<int> working = input;
    const auto start = std::chrono::steady_clock::now();
    sorter(working);
    const auto end = std::chrono::steady_clock::now();
    if (!is_sorted_non_decreasing(working)) {
        throw std::logic_error(name + " 排序结果错误");
    }
    return std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
}

/** @brief 验证所有排序算法在同一输入上的结果。 @param input 测试输入。 @return 无。 @complexity 取决于所有算法总耗时。 @throws 若排序结果错误则抛出 std::logic_error。 */
void verify_all_algorithms(const std::vector<int>& input) {
    const std::vector<std::pair<std::string, IntSorter>> algorithms = {
        {"bubble_sort", bubble_sort},       {"selection_sort", selection_sort},
        {"insertion_sort", insertion_sort}, {"merge_sort", merge_sort},
        {"quick_sort", quick_sort},         {"heap_sort", heap_sort},
        {"counting_sort", counting_sort},
    };

    std::cout << "原始数组：" << vector_to_string(input) << "\n";
    for (const auto& [name, sorter] : algorithms) {
        std::vector<int> working = input;
        sorter(working);
        std::cout << name << " => " << vector_to_string(working) << "\n";
        if (!is_sorted_non_decreasing(working)) {
            throw std::logic_error(name + " 未能正确排序");
        }
    }
}

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity 取决于测试数组规模与算法总耗时。 @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 多种排序算法对普通无序数组排序\n";
    verify_all_algorithms({5, 1, 4, 2, 8, 5, 0, -3, 9});
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity 取决于测试数组规模与算法总耗时。 @throws 传播内部异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 空数组、单元素、已排序、逆序、重复元素\n";
    verify_all_algorithms({});
    verify_all_algorithms({42});
    verify_all_algorithms({1, 2, 3, 4, 5});
    verify_all_algorithms({5, 4, 3, 2, 1});
    verify_all_algorithms({7, 7, 7, 7, 7});
}

/** @brief 运行性能对比测试。 @param 无。 @return 无。 @complexity 取决于各排序算法本身。 @throws 传播内部异常。 */
void run_performance_comparison() {
    std::cout << "\n[性能对比] 在同一批随机数据上比较不同算法耗时（微秒）\n";
    std::mt19937 rng(20260326);
    std::uniform_int_distribution<int> dist(-1000, 1000);
    std::vector<int> data(800);
    for (int& value : data) {
        value = dist(rng);
    }

    const std::vector<std::pair<std::string, IntSorter>> algorithms = {
        {"bubble_sort", bubble_sort},       {"selection_sort", selection_sort},
        {"insertion_sort", insertion_sort}, {"merge_sort", merge_sort},
        {"quick_sort", quick_sort},         {"heap_sort", heap_sort},
        {"counting_sort", counting_sort},
    };

    for (const auto& [name, sorter] : algorithms) {
        const long long elapsed = benchmark_sort(name, sorter, data);
        std::cout << name << ": " << elapsed << " us\n";
    }
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity 取决于测试规模与所有算法总耗时。 @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== 排序算法参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_performance_comparison();
    std::cout << "===== 排序算法参考实现测试结束 =====\n";
    return 0;
}