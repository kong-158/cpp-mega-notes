// 练习文件：Trie（字典树）
// notes/ 章节路径：
// 1. notes/02_data_structures/09_advanced_structures.md
// 2. notes/02_data_structures/01_complexity_analysis.md
// 3. notes/03_cs106L/07_move_semantics_rvalue.md
// 4. notes/03_cs106L/08_raii_smart_pointers.md
// 5. notes/04_cs106B/04_pointer_structures.md
// 核心知识点列表：
// - Trie 的多叉树路径表示
// - 字符到子结点下标的映射
// - 前缀统计与单词结束标记
// - 删除单词时的回溯清理
// - Rule of Five 与递归深拷贝/释放
// 复杂度总览表（留空让我填）：
// | 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <array>
#include <cstddef>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class Trie {
public:
    Trie();
    Trie(const Trie& other);
    Trie(Trie&& other) noexcept;
    Trie& operator=(const Trie& other);
    Trie& operator=(Trie&& other) noexcept;
    ~Trie();

    bool insert(const std::string& word);
    bool contains(const std::string& word) const;
    bool starts_with(const std::string& prefix) const;
    bool erase(const std::string& word);
    int count_prefix(const std::string& prefix) const;
    void clear() noexcept;
    int size() const noexcept;
    bool empty() const noexcept;
    std::string to_string() const;
    void print(const std::string& label = "Trie") const;

private:
    struct Node {
        std::array<Node*, 26> children;
        bool is_end;
        int pass_count;
        int end_count;
        Node();
    };

    Node* root_;
    int word_count_;

    static int char_to_index(char ch);
    static void validate_word(const std::string& word);
    void ensure_root();
    const Node* traverse(const std::string& word) const noexcept;
    bool erase_impl(Node* node, const std::string& word, std::size_t depth) noexcept;
    static Node* clone_subtree(const Node* node);
    static void delete_subtree(Node* node) noexcept;
    static void collect_words(const Node* node, std::string& path, std::vector<std::string>& words);
    void swap(Trie& other) noexcept;
};

Trie::Node::Node() : children{}, is_end(false), pass_count(0), end_count(0) {
    // TODO: 初始化 Trie 结点。
    // HINT: 26 个子指针都应先为空。
    // HINT: 结束标记与计数信息都从 0/false 开始。
}

Trie::Trie() : root_(nullptr), word_count_(0) {
    // TODO: 创建根结点并初始化单词数量。
    // HINT: 即使还没插入任何单词，也建议保留一个根结点。
    // HINT: 根结点本身不对应具体字符。
}

Trie::Trie(const Trie& other) : root_(nullptr), word_count_(0) {
    // TODO: 深拷贝整棵字典树。
    // HINT: 不能共享任何子结点。
    // HINT: 可写递归 clone_subtree 辅助函数。
}

Trie::Trie(Trie&& other) noexcept : root_(nullptr), word_count_(0) {
    // TODO: O(1) 接管 other 的根指针和规模信息。
    // HINT: 接管后将 other 置为空状态。
    // HINT: 不需要逐结点复制。
}

Trie& Trie::operator=(const Trie& other) {
    // TODO: 完成拷贝赋值。
    // HINT: 优先考虑 copy-and-swap。
    // HINT: 注意自赋值与异常安全。
    throw std::logic_error("TODO: 实现 Trie 拷贝赋值");
}

Trie& Trie::operator=(Trie&& other) noexcept {
    // TODO: 完成移动赋值。
    // HINT: 先释放旧树，再接管新资源。
    // HINT: 别忘了把 other 清空。
    throw std::logic_error("TODO: 实现 Trie 移动赋值");
}

Trie::~Trie() {
    // TODO: 释放整棵字典树。
    // HINT: 可先 clear() 释放根以下子树，再 delete 根结点。
    // HINT: nullptr 删除是安全的。
}

bool Trie::insert(const std::string& word) {
    // TODO: 沿单词路径插入结点并更新统计信息。
    // HINT: 插入前可先判断单词是否已存在。
    // HINT: 不存在的子结点需要动态创建。
    throw std::logic_error("TODO: 实现 Trie::insert");
}

bool Trie::contains(const std::string& word) const {
    // TODO: 判断单词是否完整存在于 Trie 中。
    // HINT: 路径存在不等于单词存在，还要检查结束标记。
    // HINT: 可复用 traverse 辅助函数。
    throw std::logic_error("TODO: 实现 Trie::contains");
}

bool Trie::starts_with(const std::string& prefix) const {
    // TODO: 判断某个前缀路径是否存在。
    // HINT: 只要能顺着 prefix 走到对应结点即可。
    // HINT: 不需要检查结束标记。
    throw std::logic_error("TODO: 实现 Trie::starts_with");
}

bool Trie::erase(const std::string& word) {
    // TODO: 删除一个单词，并在必要时回收无用结点。
    // HINT: 先确认单词存在，再递归回溯删除。
    // HINT: 注意多个单词共享前缀时不能误删公共路径。
    throw std::logic_error("TODO: 实现 Trie::erase");
}

int Trie::count_prefix(const std::string& prefix) const {
    // TODO: 返回拥有该前缀的单词数量。
    // HINT: 若结点中维护 pass_count，可直接返回。
    // HINT: 前缀不存在时结果应为 0。
    throw std::logic_error("TODO: 实现 Trie::count_prefix");
}

void Trie::clear() noexcept {
    // TODO: 清空所有单词，但保留可复用的根结点。
    // HINT: 递归释放根结点以下所有子树。
    // HINT: 清空后单词数量应归零。
}

int Trie::size() const noexcept {
    // TODO: 返回当前不同单词数量。
    // HINT: O(1) 直接返回 word_count_。
    // HINT: 不需要重新遍历整棵树统计。
    return 0;
}

bool Trie::empty() const noexcept {
    // TODO: 判断 Trie 是否为空。
    // HINT: 常见条件是 word_count_ == 0。
    // HINT: 根结点存在不代表非空。
    return false;
}

std::string Trie::to_string() const {
    // TODO: 以字典序收集所有单词并格式化输出。
    // HINT: 可用 DFS + path 字符串。
    // HINT: 命中结束标记时把当前路径加入结果。
    throw std::logic_error("TODO: 实现 Trie::to_string");
}

void Trie::print(const std::string& label) const {
    // TODO: 输出 Trie 概览与单词集合。
    // HINT: 可打印 size 信息。
    // HINT: 复用 to_string()。
}

int Trie::char_to_index(char ch) {
    // TODO: 把字符映射到 [0, 25]。
    // HINT: 本题可限定只支持小写字母 a-z。
    // HINT: 非法字符可直接抛异常。
    return 0;
}

void Trie::validate_word(const std::string& word) {
    // TODO: 校验字符串中的每个字符是否合法。
    // HINT: 可逐字符调用 char_to_index。
    // HINT: 空串是否允许由你的实现策略决定，但要保持一致。
}

void Trie::ensure_root() {
    // TODO: 确保根结点存在。
    // HINT: 常见做法是 root_ 为空时 new 一个 Node。
    // HINT: 对移动后对象复用时尤其有用。
}

const Trie::Node* Trie::traverse(const std::string& word) const noexcept {
    // TODO: 沿字符串路径向下查找对应结点。
    // HINT: 任意一步缺失子结点就应返回 nullptr。
    // HINT: 成功走完后返回最终结点指针。
    return nullptr;
}

bool Trie::erase_impl(Node* node, const std::string& word, std::size_t depth) noexcept {
    // TODO: 递归删除单词路径，并告诉父结点当前结点是否可回收。
    // HINT: 回溯时检查“是否是单词结尾”和“是否仍有子结点”。
    // HINT: 根结点通常不直接删除。
    return false;
}

Trie::Node* Trie::clone_subtree(const Node* node) {
    // TODO: 深拷贝一棵子树。
    // HINT: 先复制当前结点字段，再递归复制 26 个孩子。
    // HINT: 空指针子树直接返回 nullptr。
    return nullptr;
}

void Trie::delete_subtree(Node* node) noexcept {
    // TODO: 递归释放一棵子树。
    // HINT: 先删孩子，再删当前结点。
    // HINT: nullptr 直接返回。
}

void Trie::collect_words(const Node* node, std::string& path, std::vector<std::string>& words) {
    // TODO: DFS 收集当前子树下的所有单词。
    // HINT: 命中结束标记时把 path 加入结果。
    // HINT: 进入孩子前 push_back 字符，回溯时 pop_back。
}

void Trie::swap(Trie& other) noexcept {
    // TODO: 交换 root_ 与 word_count_。
    // HINT: 可使用 std::swap。
    // HINT: 常用于 copy-and-swap。
}

int main() {
    // 测试用例输入数据（正常）：插入 "app"、"apple"、"apt"、"bat"，然后 contains("apple")、starts_with("ap")、count_prefix("ap")、erase("apple")
    // 预期输出提示：应能正确判断完整单词与前缀；删除后共享前缀单词仍保留；拷贝后修改副本不影响原对象。

    // 测试用例输入数据（边界）：空 Trie，insert("")，重复 insert("")，erase("cat")，clear() 后重新插入 "code"、"coder"
    // 预期输出提示：空串与重复插入按设定策略处理；删除不存在单词返回失败；clear 后可继续复用。

    // 测试用例输入数据（异常）：insert("App") 或 starts_with("ab1")
    // 预期输出提示：遇到非法字符应抛出异常并打印异常信息。

    return 0;
}