#include <initializer_list>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

/**
 * @file bst_solution.cpp
 * @brief 二叉搜索树完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | BST() | O(1) | 初始化空树 |
 * | BST(init) | 平均 O(n log n)，最坏 O(n^2) | 依次插入建树 |
 * | 拷贝构造 | O(n) | 深拷贝整棵树 |
 * | 移动构造 | O(1) | 接管根指针 |
 * | 拷贝赋值 | O(n) | copy-and-swap |
 * | 移动赋值 | O(1) | 释放旧树后接管 |
 * | 析构 | O(n) | 后序释放所有结点 |
 * | insert / contains / remove | 平均 O(log n)，最坏 O(n) | 与树高相关 |
 * | find_min / find_max | 平均 O(log n)，最坏 O(n) | 沿单链向下 |
 * | inorder_string | O(n) | 中序遍历 |
 * | clear | O(n) | 释放所有结点 |
 */
class BST {
public:
    /** @brief 默认构造空二叉搜索树。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    BST() : root_(nullptr), size_(0) {}

    /** @brief 使用初始化列表构造二叉搜索树。 @param init 初始化元素序列。 @return 无。 @complexity 平均 O(n log n)，最坏 O(n^2) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    BST(std::initializer_list<int> init) : BST() {
        for (int value : init) {
            insert(value);
        }
    }

    /** @brief 拷贝构造函数。 @param other 被拷贝对象。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    BST(const BST& other) : root_(clone(other.root_)), size_(other.size_) {}

    /** @brief 移动构造函数。 @param other 即将被移动的对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    BST(BST&& other) noexcept : root_(other.root_), size_(other.size_) {
        other.root_ = nullptr;
        other.size_ = 0;
    }

    /** @brief 拷贝赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    BST& operator=(const BST& other) {
        if (this == &other) {
            return *this;
        }
        BST temp(other);
        swap(temp);
        return *this;
    }

    /** @brief 移动赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(1) @throws 不抛出异常。 */
    BST& operator=(BST&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        clear();
        root_ = other.root_;
        size_ = other.size_;
        other.root_ = nullptr;
        other.size_ = 0;
        return *this;
    }

    /** @brief 析构函数。 @param 无。 @return 无。 @complexity O(n) @throws 不抛出异常。 */
    ~BST() { clear(); }

    /** @brief 插入一个值。 @param value 待插入值。 @return 若插入成功返回 true，若值已存在返回 false。 @complexity 平均 O(log n)，最坏 O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    bool insert(int value) {
        return insert(root_, value);
    }

    /** @brief 判断某个值是否存在。 @param value 待查找值。 @return 若存在返回 true，否则返回 false。 @complexity 平均 O(log n)，最坏 O(n) @throws 不抛出异常。 */
    bool contains(int value) const {
        Node* current = root_;
        while (current != nullptr) {
            if (value < current->value) {
                current = current->left;
            } else if (value > current->value) {
                current = current->right;
            } else {
                return true;
            }
        }
        return false;
    }

    /** @brief 删除一个值。 @param value 待删除值。 @return 若删除成功返回 true，若值不存在返回 false。 @complexity 平均 O(log n)，最坏 O(n) @throws 不抛出异常。 */
    bool remove(int value) {
        return remove(root_, value);
    }

    /** @brief 获取最小值。 @param 无。 @return 树中最小元素。 @complexity 平均 O(log n)，最坏 O(n) @throws std::out_of_range 当树为空时抛出。 */
    int find_min() const {
        check_not_empty();
        return find_min_node(root_)->value;
    }

    /** @brief 获取最大值。 @param 无。 @return 树中最大元素。 @complexity 平均 O(log n)，最坏 O(n) @throws std::out_of_range 当树为空时抛出。 */
    int find_max() const {
        check_not_empty();
        Node* current = root_;
        while (current->right != nullptr) {
            current = current->right;
        }
        return current->value;
    }

    /** @brief 清空整棵树。 @param 无。 @return 无。 @complexity O(n) @throws 不抛出异常。 */
    void clear() noexcept {
        destroy(root_);
        root_ = nullptr;
        size_ = 0;
    }

    /** @brief 获取结点数量。 @param 无。 @return 当前结点个数。 @complexity O(1) @throws 不抛出异常。 */
    int size() const noexcept { return size_; }

    /** @brief 判断树是否为空。 @param 无。 @return 若为空返回 true，否则返回 false。 @complexity O(1) @throws 不抛出异常。 */
    bool empty() const noexcept { return size_ == 0; }

    /** @brief 以中序遍历生成有序字符串。 @param 无。 @return 按升序排列的字符串表示。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    std::string inorder_string() const {
        std::ostringstream out;
        bool first = true;
        inorder(root_, out, first);
        return out.str();
    }

    /** @brief 输出树的中序遍历结果。 @param label 输出标签。 @return 无。 @complexity O(n) @throws 可能因流输出失败抛出 std::ios_base::failure。 */
    void print_inorder(const std::string& label = "BST 中序") const {
        std::cout << label << ": ";
        const std::string result = inorder_string();
        if (result.empty()) {
            std::cout << "(empty)";
        } else {
            std::cout << result;
        }
        std::cout << "\n";
    }

private:
    struct Node {
        int value;
        Node* left;
        Node* right;
        /** @brief 构造一个树结点。 @param v 结点值。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
        explicit Node(int v) : value(v), left(nullptr), right(nullptr) {}
    };

    Node* root_;
    int size_;

    /** @brief 递归深拷贝一棵子树。 @param node 原子树根结点。 @return 新子树根结点。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    static Node* clone(Node* node) {
        if (node == nullptr) {
            return nullptr;
        }
        Node* new_node = new Node(node->value);
        new_node->left = clone(node->left);
        new_node->right = clone(node->right);
        return new_node;
    }

    /** @brief 递归释放一棵子树。 @param node 子树根结点。 @return 无。 @complexity O(n) @throws 不抛出异常。 */
    static void destroy(Node* node) noexcept {
        if (node == nullptr) {
            return;
        }
        // 关键步骤：后序释放，确保先删孩子再删当前结点。
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    /** @brief 在子树中插入值。 @param node 当前子树根指针引用。 @param value 待插入值。 @return 是否成功插入。 @complexity 平均 O(log n)，最坏 O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    bool insert(Node*& node, int value) {
        if (node == nullptr) {
            node = new Node(value);
            ++size_;
            return true;
        }
        if (value < node->value) {
            return insert(node->left, value);
        }
        if (value > node->value) {
            return insert(node->right, value);
        }
        // 边界情况：本实现不插入重复值。
        return false;
    }

    /** @brief 在子树中删除值。 @param node 当前子树根指针引用。 @param value 待删除值。 @return 是否成功删除。 @complexity 平均 O(log n)，最坏 O(n) @throws 不抛出异常。 */
    bool remove(Node*& node, int value) {
        if (node == nullptr) {
            return false;
        }
        if (value < node->value) {
            return remove(node->left, value);
        }
        if (value > node->value) {
            return remove(node->right, value);
        }

        // 关键步骤：找到目标结点后分三种情况处理。
        if (node->left == nullptr && node->right == nullptr) {
            delete node;
            node = nullptr;
            --size_;
            return true;
        }
        if (node->left == nullptr) {
            Node* old = node;
            node = node->right;
            delete old;
            --size_;
            return true;
        }
        if (node->right == nullptr) {
            Node* old = node;
            node = node->left;
            delete old;
            --size_;
            return true;
        }

        // 关键步骤：双孩子时，使用右子树最小值（中序后继）覆盖当前值，再递归删除后继。
        Node* successor = find_min_node(node->right);
        node->value = successor->value;
        return remove(node->right, successor->value);
    }

    /** @brief 找到子树中的最小结点。 @param node 子树根结点。 @return 最小结点指针。 @complexity 平均 O(log n)，最坏 O(n) @throws 不抛出异常。 */
    static Node* find_min_node(Node* node) noexcept {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    /** @brief 中序遍历并写入输出流。 @param node 当前结点。 @param out 输出流。 @param first 是否为第一个输出元素。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    static void inorder(Node* node, std::ostringstream& out, bool& first) {
        if (node == nullptr) {
            return;
        }
        inorder(node->left, out, first);
        if (!first) {
            out << ' ';
        }
        out << node->value;
        first = false;
        inorder(node->right, out, first);
    }

    /** @brief 检查树是否非空。 @param 无。 @return 无。 @complexity O(1) @throws std::out_of_range 当树为空时抛出。 */
    void check_not_empty() const {
        if (empty()) {
            throw std::out_of_range("空 BST 无法执行该操作");
        }
    }

    /** @brief 交换两个 BST 对象的内部状态。 @param other 另一个 BST 对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void swap(BST& other) noexcept {
        std::swap(root_, other.root_);
        std::swap(size_, other.size_);
    }
};

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity O(n log n) @throws 传播内部可能出现的异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 测试插入、查找、删除、拷贝与移动\n";
    BST tree{8, 3, 10, 1, 6, 14, 4, 7, 13};
    tree.print_inorder("初始 BST 中序");
    std::cout << "是否包含 6：" << (tree.contains(6) ? "是" : "否") << "\n";
    std::cout << "最小值 = " << tree.find_min() << "，最大值 = " << tree.find_max() << "\n";
    std::cout << "删除 3（有两个孩子）结果：" << (tree.remove(3) ? "成功" : "失败") << "\n";
    tree.print_inorder("删除 3 后的 BST 中序");
    BST copied = tree;
    copied.insert(5);
    copied.print_inorder("插入 5 后的副本 BST");
    tree.print_inorder("原 BST 应保持不变");
    BST moved = std::move(copied);
    moved.print_inorder("移动构造后的 BST");
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity O(n log n) @throws 传播内部可能出现的异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 测试空树、单结点、重复插入、删除不存在元素\n";
    BST tree;
    std::cout << "空树是否为空：" << (tree.empty() ? "是" : "否") << "\n";
    std::cout << "插入 42：" << (tree.insert(42) ? "成功" : "失败") << "\n";
    std::cout << "重复插入 42：" << (tree.insert(42) ? "成功" : "失败") << "\n";
    tree.print_inorder("单结点 BST");
    std::cout << "删除不存在元素 100：" << (tree.remove(100) ? "成功" : "失败") << "\n";
    std::cout << "删除唯一元素 42：" << (tree.remove(42) ? "成功" : "失败") << "\n";
    tree.print_inorder("删除后 BST");
}

/** @brief 运行异常测试。 @param 无。 @return 无。 @complexity O(1) @throws 不主动抛出，内部异常均被捕获处理。 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 测试空树上的最值查询\n";
    try { BST tree; std::cout << tree.find_min() << "\n"; } catch (const std::exception& e) { std::cout << "捕获到 find_min 异常：" << e.what() << "\n"; }
    try { BST tree; std::cout << tree.find_max() << "\n"; } catch (const std::exception& e) { std::cout << "捕获到 find_max 异常：" << e.what() << "\n"; }
}

/** @brief 程序入口。 @param 无。 @return 程序退出状态码，成功返回 0。 @complexity O(n log n) @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== BST 参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== BST 参考实现测试结束 =====\n";
    return 0;
}
