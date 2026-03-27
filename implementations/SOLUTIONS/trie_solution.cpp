#include <array>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

/**
 * @file trie_solution.cpp
 * @brief Trie（字典树）完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | Trie() | O(1) | 创建根结点 |
 * | 拷贝构造 | O(N) | 深拷贝整棵字典树 |
 * | 移动构造 | O(1) | 直接接管根指针 |
 * | 拷贝赋值 | O(N) | copy-and-swap |
 * | 移动赋值 | O(1) | 释放旧资源后接管 |
 * | 析构 / clear | O(N) | 释放所有结点 |
 * | insert / contains / starts_with | O(L) | L 为字符串长度 |
 * | erase | O(L) | 沿单词路径回溯删除 |
 * | count_prefix | O(L) | 前缀结点中维护经过次数 |
 * | to_string | O(N) | DFS 枚举所有单词 |
 */
class Trie {
public:
    /** @brief 默认构造函数。 @param 无。 @return 无。 @complexity O(1) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    Trie() : root_(new Node()), word_count_(0) {}

    /** @brief 拷贝构造函数。 @param other 被拷贝对象。 @return 无。 @complexity O(N) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    Trie(const Trie& other) : root_(clone_subtree(other.root_)), word_count_(other.word_count_) {}

    /** @brief 移动构造函数。 @param other 被移动对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    Trie(Trie&& other) noexcept : root_(other.root_), word_count_(other.word_count_) {
        other.root_ = nullptr;
        other.word_count_ = 0;
    }

    /** @brief 拷贝赋值运算符。 @param other 赋值来源。 @return 当前对象引用。 @complexity O(N) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    Trie& operator=(const Trie& other) {
        if (this == &other) {
            return *this;
        }
        Trie temp(other);
        swap(temp);
        return *this;
    }

    /** @brief 移动赋值运算符。 @param other 赋值来源。 @return 当前对象引用。 @complexity O(1) @throws 不抛出异常。 */
    Trie& operator=(Trie&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        clear();
        delete root_;
        root_ = other.root_;
        word_count_ = other.word_count_;
        other.root_ = nullptr;
        other.word_count_ = 0;
        return *this;
    }

    /** @brief 析构函数。 @param 无。 @return 无。 @complexity O(N) @throws 不抛出异常。 */
    ~Trie() {
        clear();
        delete root_;
    }

    /** @brief 插入一个单词。 @param word 待插入单词，只允许小写字母。 @return 若成功插入新单词返回 true，若单词已存在返回 false。 @complexity O(L) @throws 若字符串包含非法字符则抛出 std::invalid_argument。 */
    bool insert(const std::string& word) {
        ensure_root();
        validate_word(word);

        if (contains(word)) {
            // 边界情况：若单词已存在，本实现采用集合语义，不重复计数。
            return false;
        }

        Node* current = root_;
        ++current->pass_count;

        // 关键步骤：沿字符串逐字符向下扩展路径，不存在的结点即新建。
        for (char ch : word) {
            const int index = char_to_index(ch);
            if (current->children[static_cast<std::size_t>(index)] == nullptr) {
                current->children[static_cast<std::size_t>(index)] = new Node();
            }
            current = current->children[static_cast<std::size_t>(index)];
            ++current->pass_count;
        }

        current->is_end = true;
        ++current->end_count;
        ++word_count_;
        // 时间复杂度：O(L)，因为每个字符只访问一次固定大小分支数组。
        return true;
    }

    /** @brief 判断单词是否存在。 @param word 待查询单词。 @return 存在返回 true，否则返回 false。 @complexity O(L) @throws 若字符串包含非法字符则抛出 std::invalid_argument。 */
    bool contains(const std::string& word) const {
        validate_word(word);
        const Node* node = traverse(word);
        return node != nullptr && node->is_end;
    }

    /** @brief 判断某前缀是否存在。 @param prefix 待查询前缀。 @return 若存在至少一个单词拥有该前缀则返回 true。 @complexity O(L) @throws 若字符串包含非法字符则抛出 std::invalid_argument。 */
    bool starts_with(const std::string& prefix) const {
        validate_word(prefix);
        return traverse(prefix) != nullptr;
    }

    /** @brief 删除一个单词。 @param word 待删除单词。 @return 若删除成功返回 true，不存在则返回 false。 @complexity O(L) @throws 若字符串包含非法字符则抛出 std::invalid_argument。 */
    bool erase(const std::string& word) {
        ensure_root();
        validate_word(word);
        if (!contains(word)) {
            // 边界情况：删除不存在的单词时直接返回 false，不做任何修改。
            return false;
        }

        erase_impl(root_, word, 0);
        --word_count_;
        // 时间复杂度：O(L)，因为只沿着单词路径下降并在回溯时做常数操作。
        return true;
    }

    /** @brief 统计具有指定前缀的单词数量。 @param prefix 目标前缀。 @return 单词个数。 @complexity O(L) @throws 若字符串包含非法字符则抛出 std::invalid_argument。 */
    int count_prefix(const std::string& prefix) const {
        validate_word(prefix);
        const Node* node = traverse(prefix);
        if (node == nullptr) {
            return 0;
        }
        return node->pass_count;
    }

    /** @brief 清空整棵字典树。 @param 无。 @return 无。 @complexity O(N) @throws 不抛出异常。 */
    void clear() noexcept {
        if (root_ == nullptr) {
            return;
        }

        // 关键步骤：只递归释放根结点以下的子树，根对象自身保留用于后续复用。
        for (Node*& child : root_->children) {
            delete_subtree(child);
            child = nullptr;
        }
        root_->is_end = false;
        root_->end_count = 0;
        root_->pass_count = 0;
        word_count_ = 0;
    }

    /** @brief 获取单词数量。 @param 无。 @return 当前已存储的不同单词数。 @complexity O(1) @throws 不抛出异常。 */
    int size() const noexcept { return word_count_; }

    /** @brief 判断是否为空。 @param 无。 @return 若没有单词则返回 true。 @complexity O(1) @throws 不抛出异常。 */
    bool empty() const noexcept { return word_count_ == 0; }

    /** @brief 将所有单词按字典序格式化为字符串。 @param 无。 @return 格式化结果。 @complexity O(N) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    std::string to_string() const {
        std::vector<std::string> words;
        std::string path;
        collect_words(root_, path, words);

        std::ostringstream out;
        out << "[";
        for (std::size_t i = 0; i < words.size(); ++i) {
            out << words[i];
            if (i + 1 < words.size()) {
                out << ", ";
            }
        }
        out << "]";
        return out.str();
    }

    /** @brief 输出字典树信息。 @param label 输出标签。 @return 无。 @complexity O(N) @throws 可能因流输出失败抛出 std::ios_base::failure。 */
    void print(const std::string& label = "Trie") const {
        std::cout << label << " [size=" << word_count_ << "]\n";
        std::cout << "单词集合：" << to_string() << "\n";
    }

private:
    struct Node {
        std::array<Node*, 26> children;
        bool is_end;
        int pass_count;
        int end_count;

        /** @brief 构造 Trie 结点。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
        Node() : children{}, is_end(false), pass_count(0), end_count(0) {}
    };

    Node* root_;
    int word_count_;

    /** @brief 将字符映射到子结点下标。 @param ch 小写字母。 @return 对应下标。 @complexity O(1) @throws 若字符不在 a-z 范围内则抛出 std::invalid_argument。 */
    static int char_to_index(char ch) {
        if (ch < 'a' || ch > 'z') {
            throw std::invalid_argument("Trie 仅支持小写字母 a-z");
        }
        return ch - 'a';
    }

    /** @brief 校验字符串是否合法。 @param word 待校验字符串。 @return 无。 @complexity O(L) @throws 若存在非法字符则抛出 std::invalid_argument。 */
    static void validate_word(const std::string& word) {
        for (char ch : word) {
            char_to_index(ch);
        }
    }

    /** @brief 确保根结点存在。 @param 无。 @return 无。 @complexity O(1) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    void ensure_root() {
        if (root_ == nullptr) {
            root_ = new Node();
        }
    }

    /** @brief 沿路径查找结点。 @param word 目标字符串。 @return 对应结点指针，若不存在则返回 nullptr。 @complexity O(L) @throws 不抛出异常。 */
    const Node* traverse(const std::string& word) const noexcept {
        const Node* current = root_;
        for (char ch : word) {
            if (current == nullptr) {
                return nullptr;
            }
            const int index = ch - 'a';
            current = current->children[static_cast<std::size_t>(index)];
        }
        return current;
    }

    /** @brief 递归删除单词路径并回收无用结点。 @param node 当前结点。 @param word 目标单词。 @param depth 当前深度。 @return 若当前结点可被父结点删除则返回 true。 @complexity O(L) @throws 不抛出异常。 */
    bool erase_impl(Node* node, const std::string& word, std::size_t depth) noexcept {
        if (node == nullptr) {
            return false;
        }

        --node->pass_count;

        if (depth == word.size()) {
            node->is_end = false;
            node->end_count = 0;
        } else {
            const int index = word[depth] - 'a';
            Node* child = node->children[static_cast<std::size_t>(index)];
            const bool should_delete_child = erase_impl(child, word, depth + 1);
            if (should_delete_child) {
                delete child;
                node->children[static_cast<std::size_t>(index)] = nullptr;
            }
        }

        if (node == root_) {
            return false;
        }

        if (node->is_end || node->pass_count > 0) {
            return false;
        }

        for (Node* child : node->children) {
            if (child != nullptr) {
                return false;
            }
        }
        return true;
    }

    /** @brief 深拷贝一棵子树。 @param node 子树根结点。 @return 新子树根指针。 @complexity O(N) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    static Node* clone_subtree(const Node* node) {
        if (node == nullptr) {
            return nullptr;
        }

        Node* copy = new Node();
        copy->is_end = node->is_end;
        copy->pass_count = node->pass_count;
        copy->end_count = node->end_count;
        for (std::size_t i = 0; i < node->children.size(); ++i) {
            copy->children[i] = clone_subtree(node->children[i]);
        }
        return copy;
    }

    /** @brief 递归释放一棵子树。 @param node 子树根指针。 @return 无。 @complexity O(N) @throws 不抛出异常。 */
    static void delete_subtree(Node* node) noexcept {
        if (node == nullptr) {
            return;
        }

        for (Node* child : node->children) {
            delete_subtree(child);
        }
        delete node;
    }

    /** @brief DFS 收集所有单词。 @param node 当前结点。 @param path 当前路径。 @param words 结果数组。 @return 无。 @complexity O(N) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    static void collect_words(const Node* node, std::string& path, std::vector<std::string>& words) {
        if (node == nullptr) {
            return;
        }

        if (node->is_end) {
            words.push_back(path);
        }

        for (std::size_t i = 0; i < node->children.size(); ++i) {
            if (node->children[i] != nullptr) {
                path.push_back(static_cast<char>('a' + static_cast<int>(i)));
                collect_words(node->children[i], path, words);
                path.pop_back();
            }
        }
    }

    /** @brief 交换内部状态。 @param other 另一个 Trie。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void swap(Trie& other) noexcept {
        std::swap(root_, other.root_);
        std::swap(word_count_, other.word_count_);
    }
};

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity O(N) @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 插入、查询、前缀统计、删除、拷贝与移动\n";
    Trie trie;
    trie.insert("app");
    trie.insert("apple");
    trie.insert("apt");
    trie.insert("bat");
    trie.print("初始 Trie");
    std::cout << "contains(apple)：" << (trie.contains("apple") ? "是" : "否") << "\n";
    std::cout << "starts_with(ap)：" << (trie.starts_with("ap") ? "是" : "否") << "\n";
    std::cout << "前缀 ap 的数量：" << trie.count_prefix("ap") << "\n";
    std::cout << "删除 apple：" << (trie.erase("apple") ? "成功" : "失败") << "\n";
    trie.print("删除后的 Trie");

    Trie copied = trie;
    copied.insert("apply");
    copied.print("副本插入 apply 后");
    trie.print("原 Trie 应保持不变");

    Trie moved = std::move(copied);
    moved.print("移动构造后的 Trie");
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity O(N) @throws 传播内部异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 空串、重复插入、删除不存在、clear 后复用\n";
    Trie trie;
    std::cout << "新 Trie 是否为空：" << (trie.empty() ? "是" : "否") << "\n";
    std::cout << "插入空串：" << (trie.insert("") ? "成功" : "失败") << "\n";
    std::cout << "重复插入空串：" << (trie.insert("") ? "成功" : "失败") << "\n";
    std::cout << "是否包含空串：" << (trie.contains("") ? "是" : "否") << "\n";
    std::cout << "删除不存在的 cat：" << (trie.erase("cat") ? "成功" : "失败") << "\n";
    trie.clear();
    std::cout << "clear 后是否为空：" << (trie.empty() ? "是" : "否") << "\n";
    trie.insert("code");
    trie.insert("coder");
    trie.print("clear 后复用的 Trie");
}

/** @brief 运行异常测试。 @param 无。 @return 无。 @complexity O(1) @throws 不主动抛出，内部异常被捕获。 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 非法字符\n";
    try {
        Trie trie;
        trie.insert("App");
    } catch (const std::exception& e) {
        std::cout << "捕获到插入异常：" << e.what() << "\n";
    }

    try {
        Trie trie;
        trie.starts_with("ab1");
    } catch (const std::exception& e) {
        std::cout << "捕获到前缀异常：" << e.what() << "\n";
    }
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity O(N) @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== Trie 参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== Trie 参考实现测试结束 =====\n";
    return 0;
}