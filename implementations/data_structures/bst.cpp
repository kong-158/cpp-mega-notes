// 练习文件：二叉搜索树（BST）
// notes/ 章节路径：
// 1. notes/02_data_structures/04_trees_bst.md
// 2. notes/02_data_structures/01_complexity_analysis.md
// 3. notes/03_cs106L/07_move_semantics_rvalue.md
// 4. notes/03_cs106L/08_raii_smart_pointers.md
// 核心知识点列表：
// - BST 左小右大的有序性质
// - 递归插入、查找、删除
// - 删除结点时的三种情况分类讨论
// - 中序遍历得到有序序列
// - Rule of Five 与树形动态内存管理
// 复杂度总览表（留空让我填）：
// | 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <initializer_list>
#include <sstream>
#include <stdexcept>
#include <string>

class BST {
public:
    BST();
    BST(std::initializer_list<int> init);
    BST(const BST& other);
    BST(BST&& other) noexcept;
    BST& operator=(const BST& other);
    BST& operator=(BST&& other) noexcept;
    ~BST();

    bool insert(int value);
    bool contains(int value) const;
    bool remove(int value);
    int find_min() const;
    int find_max() const;
    void clear() noexcept;
    int size() const noexcept;
    bool empty() const noexcept;
    std::string inorder_string() const;
    void print_inorder(const std::string& label = "BST 中序") const;

private:
    struct Node {
        int value;
        Node* left;
        Node* right;
        explicit Node(int v);
    };

    Node* root_;
    int size_;

    static Node* clone(Node* node);
    static void destroy(Node* node) noexcept;
    bool insert(Node*& node, int value);
    bool remove(Node*& node, int value);
    static Node* find_min_node(Node* node) noexcept;
    static void inorder(Node* node, std::ostringstream& out, bool& first);
    void check_not_empty() const;
    void swap(BST& other) noexcept;
};

BST::Node::Node(int v) : value(v), left(nullptr), right(nullptr) {
    // TODO: 初始化结点值，并将左右孩子设为空。
    // HINT: 结点刚创建时通常没有孩子。
    // HINT: 这里是最基础的资源状态初始化。
}

BST::BST() : root_(nullptr), size_(0) {
    // TODO: 初始化空 BST。
    // HINT: 根指针设为空。
    // HINT: 结点数量从 0 开始。
}

BST::BST(std::initializer_list<int> init) : root_(nullptr), size_(0) {
    // TODO: 依次把初始化列表中的值插入 BST。
    // HINT: 可复用公有 insert。
    // HINT: 注意重复值插入策略。
}

BST::BST(const BST& other) : root_(nullptr), size_(0) {
    // TODO: 深拷贝 other 的整棵树。
    // HINT: 可写一个 clone 辅助函数递归复制。
    // HINT: size_ 也要与拷贝结果一致。
}

BST::BST(BST&& other) noexcept : root_(nullptr), size_(0) {
    // TODO: 以 O(1) 接管 other 的根指针和结点数量。
    // HINT: 不需要逐结点复制。
    // HINT: 接管后要把 other 置为空树。
}

BST& BST::operator=(const BST& other) {
    // TODO: 处理自赋值并完成深拷贝。
    // HINT: copy-and-swap 写法更稳妥。
    // HINT: 关注异常安全和资源释放。
    throw std::logic_error("TODO: 实现 BST 拷贝赋值");
}

BST& BST::operator=(BST&& other) noexcept {
    // TODO: 处理自移动；释放旧树；接管 other 的根指针。
    // HINT: 可先 clear()。
    // HINT: 接管后别忘了重置 other。
    throw std::logic_error("TODO: 实现 BST 移动赋值");
}

BST::~BST() {
    // TODO: 释放整棵树。
    // HINT: 可直接复用 clear()。
    // HINT: 删除顺序应避免悬空访问。
}

bool BST::insert(int value) {
    // TODO: 从根开始插入 value。
    // HINT: 可调用私有递归 insert(Node*&, int)。
    // HINT: 重复值是否允许，需要保持策略一致。
    throw std::logic_error("TODO: 实现 insert");
}

bool BST::contains(int value) const {
    // TODO: 按 BST 性质迭代或递归查找 value。
    // HINT: 小于往左，大于往右。
    // HINT: 找到相等值即返回 true。
    throw std::logic_error("TODO: 实现 contains");
}

bool BST::remove(int value) {
    // TODO: 从根开始删除 value。
    // HINT: 可调用私有递归 remove(Node*&, int)。
    // HINT: 删除时需区分 0/1/2 个孩子三种情况。
    throw std::logic_error("TODO: 实现 remove");
}

int BST::find_min() const {
    // TODO: 返回整棵树最小值。
    // HINT: 空树时应抛出异常。
    // HINT: 最小值位于最左侧结点。
    throw std::logic_error("TODO: 实现 find_min");
}

int BST::find_max() const {
    // TODO: 返回整棵树最大值。
    // HINT: 空树时应抛出异常。
    // HINT: 最大值位于最右侧结点。
    throw std::logic_error("TODO: 实现 find_max");
}

void BST::clear() noexcept {
    // TODO: 释放整棵树并将其重置为空。
    // HINT: 可复用 destroy(root_)。
    // HINT: 完成后别忘了 root_ = nullptr、size_ = 0。
}

int BST::size() const noexcept {
    // TODO: 返回 size_。
    // HINT: O(1) 直接返回即可。
    // HINT: 不需要遍历树。
    return 0;
}

bool BST::empty() const noexcept {
    // TODO: 判断 BST 是否为空。
    // HINT: 常见条件是 size_ == 0。
    // HINT: 应与根指针状态保持一致。
    return false;
}

std::string BST::inorder_string() const {
    // TODO: 执行中序遍历并返回结果字符串。
    // HINT: 可使用 std::ostringstream 累积输出。
    // HINT: 中序遍历结果应为升序。
    throw std::logic_error("TODO: 实现 inorder_string");
}

void BST::print_inorder(const std::string& label) const {
    // TODO: 输出中序遍历结果。
    // HINT: 可复用 inorder_string()。
    // HINT: 空树时可输出 (empty)。
}

BST::Node* BST::clone(Node* node) {
    // TODO: 递归复制一棵子树。
    // HINT: 先复制当前结点，再复制左右子树。
    // HINT: 空指针直接返回 nullptr。
    return nullptr;
}

void BST::destroy(Node* node) noexcept {
    // TODO: 以后序方式递归释放整棵子树。
    // HINT: 先删 left / right，再删当前结点。
    // HINT: 空指针直接返回。
}

bool BST::insert(Node*& node, int value) {
    // TODO: 在以 node 为根的子树中插入 value。
    // HINT: node 为空时就地创建新结点。
    // HINT: 根据 value 与 node->value 的大小递归分支。
    throw std::logic_error("TODO: 实现递归 insert");
}

bool BST::remove(Node*& node, int value) {
    // TODO: 在以 node 为根的子树中删除 value。
    // HINT: 找到目标后分叶子、单孩子、双孩子三类处理。
    // HINT: 双孩子时可用中序后继或前驱替换。
    throw std::logic_error("TODO: 实现递归 remove");
}

BST::Node* BST::find_min_node(Node* node) noexcept {
    // TODO: 找到并返回当前子树最左侧结点。
    // HINT: 循环沿 left 指针向下。
    // HINT: 调用前通常保证子树非空。
    return nullptr;
}

void BST::inorder(Node* node, std::ostringstream& out, bool& first) {
    // TODO: 对子树执行中序遍历并将结果写入 out。
    // HINT: 顺序是 left -> root -> right。
    // HINT: 可用 first 控制元素间空格。
}

void BST::check_not_empty() const {
    // TODO: 检查 BST 是否非空。
    // HINT: 若 empty() 为 true，则抛出 std::out_of_range。
    // HINT: 可被 find_min / find_max 复用。
}

void BST::swap(BST& other) noexcept {
    // TODO: 交换 root_ 与 size_。
    // HINT: 可使用 std::swap。
    // HINT: 常用于 copy-and-swap。
}

int main() {
    // 测试用例输入数据（正常）：{8,3,10,1,6,14,4,7,13}，contains(6)，find_min()，find_max()，remove(3)
    // 预期输出提示：中序遍历应保持升序；删除有两个孩子的结点后 BST 性质仍成立；拷贝后修改副本不影响原树。

    // 测试用例输入数据（边界）：空树，insert(42)，重复 insert(42)，remove(100)，remove(42)
    // 预期输出提示：重复值按设定策略处理；删除不存在元素返回失败；单结点删除后恢复为空。

    // 测试用例输入数据（异常）：find_min() on empty BST；find_max() on empty BST
    // 预期输出提示：应抛出空 BST 相关异常并打印异常信息。

    return 0;
}