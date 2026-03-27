#include <chrono>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

/**
 * @file kmp_solution.cpp
 * @brief KMP 字符串模式匹配完整参考实现。
 *
 * 复杂度总览表：
 * | 算法 / 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | brute_force_search_first | O(nm) | 朴素逐位尝试匹配 |
 * | brute_force_search_all | O(nm) | 收集所有匹配起点 |
 * | build_lps | O(m) | 构造最长真前后缀数组 |
 * | build_prefix_function | O(m) | 前缀函数写法 |
 * | kmp_search_first | O(n + m) | 主串和模式串都不回退重复扫描 |
 * | kmp_search_all | O(n + m) | 一次扫描找出所有匹配 |
 * | benchmark_matchers | 取决于被测算法 | 比较朴素算法与 KMP |
 */

/** @brief 将整数数组格式化为字符串。 @param values 数组。 @return 字符串。 @complexity O(k) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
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

/** @brief 朴素匹配，返回第一个匹配位置。 @param text 主串。 @param pattern 模式串。 @return 首次匹配下标，若不存在则返回 -1。空模式串返回 0。 @complexity O(nm) @throws 不抛出异常。 */
int brute_force_search_first(const std::string& text, const std::string& pattern) {
    if (pattern.empty()) {
        return 0;
    }
    if (pattern.size() > text.size()) {
        return -1;
    }
    for (std::size_t i = 0; i + pattern.size() <= text.size(); ++i) {
        std::size_t j = 0;
        // 为什么这样做：把模式串放到每个可能起点上逐位比较，是最直接的基线解法。
        while (j < pattern.size() && text[i + j] == pattern[j]) {
            ++j;
        }
        if (j == pattern.size()) {
            return static_cast<int>(i);
        }
    }
    // 时间复杂度：O(nm)，因为最坏情况下每个起点都要尝试匹配接近整个模式串。
    return -1;
}

/** @brief 朴素匹配，返回所有匹配位置。 @param text 主串。 @param pattern 模式串。 @return 所有匹配起点。空模式串返回 [0,1,...,n]。 @complexity O(nm) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::vector<int> brute_force_search_all(const std::string& text, const std::string& pattern) {
    std::vector<int> result;
    if (pattern.empty()) {
        for (int i = 0; i <= static_cast<int>(text.size()); ++i) {
            result.push_back(i);
        }
        return result;
    }
    for (std::size_t i = 0; i + pattern.size() <= text.size(); ++i) {
        std::size_t j = 0;
        while (j < pattern.size() && text[i + j] == pattern[j]) {
            ++j;
        }
        if (j == pattern.size()) {
            result.push_back(static_cast<int>(i));
        }
    }
    return result;
}

/** @brief 构造 KMP 的 LPS（最长真前后缀）数组。 @param pattern 模式串。 @return lps 数组。 @complexity O(m) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::vector<int> build_lps(const std::string& pattern) {
    std::vector<int> lps(pattern.size(), 0);
    int len = 0;
    for (int i = 1; i < static_cast<int>(pattern.size()); ++i) {
        // 为什么这样做：失配时不必回到 0，而是跳到“当前已知可复用的最长真前后缀长度”。
        while (len > 0 && pattern[static_cast<std::size_t>(i)] != pattern[static_cast<std::size_t>(len)]) {
            len = lps[static_cast<std::size_t>(len - 1)];
        }
        if (pattern[static_cast<std::size_t>(i)] == pattern[static_cast<std::size_t>(len)]) {
            ++len;
        }
        lps[static_cast<std::size_t>(i)] = len;
    }
    // 时间复杂度：O(m)，因为指针 i 只前进，len 总回退次数也被线性界定。
    return lps;
}

/** @brief 构造前缀函数（与 LPS 等价的另一种表述）。 @param pattern 模式串。 @return 前缀函数数组。 @complexity O(m) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::vector<int> build_prefix_function(const std::string& pattern) {
    std::vector<int> pi(pattern.size(), 0);
    for (int i = 1; i < static_cast<int>(pattern.size()); ++i) {
        int j = pi[static_cast<std::size_t>(i - 1)];
        while (j > 0 && pattern[static_cast<std::size_t>(i)] != pattern[static_cast<std::size_t>(j)]) {
            j = pi[static_cast<std::size_t>(j - 1)];
        }
        if (pattern[static_cast<std::size_t>(i)] == pattern[static_cast<std::size_t>(j)]) {
            ++j;
        }
        pi[static_cast<std::size_t>(i)] = j;
    }
    return pi;
}

/** @brief KMP 匹配，返回第一个匹配位置。 @param text 主串。 @param pattern 模式串。 @return 首次匹配位置，若不存在则返回 -1。空模式串返回 0。 @complexity O(n + m) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
int kmp_search_first(const std::string& text, const std::string& pattern) {
    if (pattern.empty()) {
        return 0;
    }
    const std::vector<int> lps = build_lps(pattern);
    int j = 0;
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
        while (j > 0 && text[static_cast<std::size_t>(i)] != pattern[static_cast<std::size_t>(j)]) {
            j = lps[static_cast<std::size_t>(j - 1)];
        }
        if (text[static_cast<std::size_t>(i)] == pattern[static_cast<std::size_t>(j)]) {
            ++j;
        }
        // 为什么这样做：当 j 达到模式串长度时，说明刚好完成一次匹配，可由当前位置反推出起点。
        if (j == static_cast<int>(pattern.size())) {
            return i - static_cast<int>(pattern.size()) + 1;
        }
    }
    // 时间复杂度：O(n + m)，因为 text 与 pattern 指针整体都只做线性推进与受限回退。
    return -1;
}

/** @brief KMP 匹配，返回所有匹配位置。 @param text 主串。 @param pattern 模式串。 @return 所有匹配起点。空模式串返回 [0,1,...,n]。 @complexity O(n + m) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::vector<int> kmp_search_all(const std::string& text, const std::string& pattern) {
    std::vector<int> result;
    if (pattern.empty()) {
        for (int i = 0; i <= static_cast<int>(text.size()); ++i) {
            result.push_back(i);
        }
        return result;
    }
    const std::vector<int> lps = build_lps(pattern);
    int j = 0;
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
        while (j > 0 && text[static_cast<std::size_t>(i)] != pattern[static_cast<std::size_t>(j)]) {
            j = lps[static_cast<std::size_t>(j - 1)];
        }
        if (text[static_cast<std::size_t>(i)] == pattern[static_cast<std::size_t>(j)]) {
            ++j;
        }
        if (j == static_cast<int>(pattern.size())) {
            result.push_back(i - static_cast<int>(pattern.size()) + 1);
            // 为什么这样做：匹配完成后不能简单清零，应回退到 lps[j-1]，以支持重叠匹配。
            j = lps[static_cast<std::size_t>(j - 1)];
        }
    }
    return result;
}

/** @brief 比较匹配算法耗时。 @param text 主串。 @param pattern 模式串。 @return 无。 @complexity 取决于被测算法总耗时。 @throws 传播内部异常。 */
void benchmark_matchers(const std::string& text, const std::string& pattern) {
    using Clock = std::chrono::steady_clock;
    auto measure = [&](const std::string& name, const std::function<void()>& fn) {
        const auto begin = Clock::now();
        fn();
        const auto end = Clock::now();
        std::cout << name << ": "
                  << std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count()
                  << " us\n";
    };

    measure("BruteForceAll", [&]() { (void)brute_force_search_all(text, pattern); });
    measure("KMPAll", [&]() { (void)kmp_search_all(text, pattern); });
}

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity 取决于字符串长度与算法总耗时。 @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 经典模式匹配\n";
    const std::string text = "ababcabcabababd";
    const std::string pattern = "ababd";
    std::cout << "text = " << text << "\n";
    std::cout << "pattern = " << pattern << "\n";
    std::cout << "LPS = " << vector_to_string(build_lps(pattern)) << "\n";
    std::cout << "Prefix Function = " << vector_to_string(build_prefix_function(pattern)) << "\n";
    std::cout << "Brute force first = " << brute_force_search_first(text, pattern) << "\n";
    std::cout << "KMP first = " << kmp_search_first(text, pattern) << "\n";

    const std::string overlap_text = "aaaaa";
    const std::string overlap_pattern = "aa";
    std::cout << "重叠匹配 KMP all = " << vector_to_string(kmp_search_all(overlap_text, overlap_pattern)) << "\n";
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity 取决于字符串长度与算法总耗时。 @throws 传播内部异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 空模式串、模式长于主串、无匹配\n";
    std::cout << "空模式首个匹配 = " << kmp_search_first("abc", "") << "\n";
    std::cout << "空模式全部匹配 = " << vector_to_string(kmp_search_all("abc", "")) << "\n";
    std::cout << "模式长于主串 = " << kmp_search_first("ab", "abcd") << "\n";
    std::cout << "无匹配结果 = " << vector_to_string(kmp_search_all("abcdefg", "xyz")) << "\n";
}

/** @brief 运行性能测试。 @param 无。 @return 无。 @complexity 取决于测试数据规模与算法总耗时。 @throws 传播内部异常。 */
void run_performance_tests() {
    std::cout << "\n[性能测试] 朴素匹配 vs KMP\n";
    std::string text(40000, 'a');
    text.push_back('b');
    std::string pattern(5000, 'a');
    pattern.push_back('b');
    benchmark_matchers(text, pattern);
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity 取决于测试规模与算法总耗时。 @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== KMP 参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_performance_tests();
    std::cout << "===== KMP 参考实现测试结束 =====\n";
    return 0;
}