// 练习文件：KMP 字符串匹配
// notes/ 章节路径：
// 1. notes/sjtu-data-structures/03_string_and_kmp.md
// 2. notes/01_cpp_basics/03_arrays_strings.md
// 3. notes/02_data_structures/01_complexity_analysis.md
// 4. notes/04_cs106B/03_sorting_searching.md
// 核心知识点列表：
// - 朴素模式匹配：从每个起点尝试逐字符比较
// - 前缀函数 / LPS：记录最长真前后缀长度
// - KMP 核心：主串指针不回退，失配时复用模式串已有信息
// - 重叠匹配：一次匹配成功后不能简单把 j 清零
// - 复杂度对比：朴素 O(nm)，KMP O(n+m)
// 复杂度总览表（留空让我填）：
// | 算法 / 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <functional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

std::string vector_to_string(const std::vector<int>& values);
int brute_force_search_first(const std::string& text, const std::string& pattern);
std::vector<int> brute_force_search_all(const std::string& text, const std::string& pattern);
std::vector<int> build_lps(const std::string& pattern);
std::vector<int> build_prefix_function(const std::string& pattern);
int kmp_search_first(const std::string& text, const std::string& pattern);
std::vector<int> kmp_search_all(const std::string& text, const std::string& pattern);
void benchmark_matchers(const std::string& text, const std::string& pattern);

std::string vector_to_string(const std::vector<int>& values) {
    // TODO: 把整数数组格式化成字符串。
    // HINT: 例如把 [0, 2, 4] 输出成可读文本。
    // HINT: LPS 数组和匹配结果列表都会复用这个函数。
    throw std::logic_error("TODO: 实现 vector_to_string");
}

int brute_force_search_first(const std::string& text, const std::string& pattern) {
    // TODO: 实现朴素匹配，返回第一个匹配位置。
    // HINT: 外层枚举起点，内层逐字符比较。
    // HINT: 注意空模式串的约定返回值。
    throw std::logic_error("TODO: 实现 brute_force_search_first");
}

std::vector<int> brute_force_search_all(const std::string& text, const std::string& pattern) {
    // TODO: 实现朴素匹配，返回所有匹配位置。
    // HINT: 与首个匹配版本类似，但命中后不要立即返回。
    // HINT: 如果要支持空模式串，需要先想清楚返回哪些位置。
    throw std::logic_error("TODO: 实现 brute_force_search_all");
}

std::vector<int> build_lps(const std::string& pattern) {
    // TODO: 构造 LPS（最长真前后缀）数组。
    // HINT: 维护当前可复用前缀长度 len。
    // HINT: 失配时不要回到 0，优先跳到更短的可复用前后缀。
    throw std::logic_error("TODO: 实现 build_lps");
}

std::vector<int> build_prefix_function(const std::string& pattern) {
    // TODO: 按前缀函数写法再实现一遍同类信息。
    // HINT: 它和 LPS 本质上描述的是同一类前后缀结构。
    // HINT: 可以把它作为对 build_lps 的交叉理解练习。
    throw std::logic_error("TODO: 实现 build_prefix_function");
}

int kmp_search_first(const std::string& text, const std::string& pattern) {
    // TODO: 实现 KMP，返回第一个匹配位置。
    // HINT: 主串指针 i 只前进，模式串指针 j 根据 lps 回退。
    // HINT: 当 j == pattern.size() 时，就找到完整匹配了。
    throw std::logic_error("TODO: 实现 kmp_search_first");
}

std::vector<int> kmp_search_all(const std::string& text, const std::string& pattern) {
    // TODO: 实现 KMP，返回所有匹配位置。
    // HINT: 匹配成功后，j 应回退到 lps[j-1] 而不是直接清零。
    // HINT: 这样才能正确处理重叠匹配。
    throw std::logic_error("TODO: 实现 kmp_search_all");
}

void benchmark_matchers(const std::string& text, const std::string& pattern) {
    // TODO: 比较朴素匹配与 KMP 的运行时间。
    // HINT: 可在同一组 text / pattern 上分别运行并计时。
    // HINT: 长串重复字符通常更容易体现 KMP 的优势。
}

int main() {
    // 测试用例输入数据（正常）：text="ababcabcabababd"，pattern="ababd"
    // 预期输出提示：应正确输出第一个匹配位置，并打印模式串的 LPS / 前缀函数数组。

    // 测试用例输入数据（重叠匹配）：text="aaaaa"，pattern="aa"
    // 预期输出提示：全部匹配位置应体现重叠，如 [0, 1, 2, 3]。

    // 测试用例输入数据（边界/性能）：空模式串、模式长于主串、长重复串
    // 预期输出提示：空模式串要按约定处理；模式过长时应无匹配；应打印朴素算法与 KMP 的耗时对比。

    return 0;
}