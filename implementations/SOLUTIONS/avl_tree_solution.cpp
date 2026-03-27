#include <algorithm>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

/**
 * @file avl_tree_solution.cpp
 * @brief AVL 树完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | AVLTree() | O(1) | 初始化空树 |
 * | AVLTree(init) | O(n log n) | 逐个插入并维持平衡 |
 * | 拷贝构造 | O(n) | 深拷贝全部结点 |
 * | 移动构造 | O(1) | 接管根指针 |
 * | 拷贝赋值 | O(n) | copy-and-swap |
 * | 移动赋值 | O(1) | 释放旧树后接管 |
 * | 析构 / clear | O(n) | 后序释放整棵树 |
 * | insert / remove / contains | O(log n) | AVL 树高度为 O(log n) |
 * | find_min / find_max | O(log n) | 沿单链向下 |
 * | inorder_string | O(n) | 中序遍历全部结点 |
 */
class AVLTree {
public:
    /** @brief 默认构造空 AVL 树。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    AVLTree() : root_(nullptr), size_(0) {}

    /** @brief 使用初始化列表构造 AVL 树。 @param init 初始化元素序列。 @return 无。 @complexity O(n log n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    AVLTree(std::initializer_list<int> init) : AVLTree() {
        for (int value : init) {
            // 关键步骤：逐个插入，让每次插入都自动完成平衡维护。
            insert(value);
        }
        // 时间复杂度：O(n log n)，因为执行 n 次对数级插入。
    }

    /** @brief 拷贝构造函数。 @param other 被拷贝对象。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    AVLTree(const AVLTree& other) : root_(clone(other.root_)), size_(other.size_) {}

    /** @brief 移动构造函数。 @param other 即将被移动的对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    AVLTree(AVLTree&& other) noexcept : root_(other.root_), size_(other.size_) {
        other.root_ = nullptr;
        other.size_ = 0;
    }

    /** @brief 拷贝赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    AVLTree& operator=(const AVLTree& other) {
        if (this == &other) {
            // 边界情况：自赋值时直接返回，避免无意义的资源操作。
            return *this;
        }
        AVLTree temp(other);
        swap(temp);
        return *this;
    }

    /** @brief 移动赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(1) @throws 不抛出异常。 */
    AVLTree& operator=(AVLTree&& other) noexcept {
        if (this == &other) {
            // 边界情况：自移动时保持对象不变即可。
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
    ~AVLTree() { clear(); }

    /** @brief 插入一个值。 @param value 待插入值。 @return 若插入成功返回 true，若已存在返回 false。 @complexity O(log n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    bool insert(int value) {
        bool inserted = false;
        root_ = insert(root_, value, inserted);
        return inserted;
    }

    /** @brief 判断值是否存在。 @param value 待查找值。 @return 存在返回 true，否则返回 false。 @complexity O(log n) @throws 不抛出异常。 */
    bool contains(int value) const {
        Node* current = root_;
        while (current != nullptr) {
            // 关键步骤：利用二叉搜索树有序性逐层缩小搜索范围。
            if (value < current->value) {
                current = current->left;
            } else if (value > current->value) {
                current = current->right;
            } else {
                return true;
            }
        }
        // 时间复杂度：O(log n)，因为 AVL 树高度受控。
        return false;
    }

    /** @brief 删除一个值。 @param value 待删除值。 @return 若删除成功返回 true，否则返回 false。 @complexity O(log n) @throws 不抛出异常。 */
    bool remove(int value) {
        bool removed = false;
        root_ = remove(root_, value, removed);
        return removed;
    }

    /** @brief 获取最小值。 @param 无。 @return 树中最小元素。 @complexity O(log n) @throws std::out_of_range 当树为空时抛出。 */
    int find_min() const {
        check_not_empty();
        return find_min_node(root_)->value;
    }

    /** @brief 获取最大值。 @param 无。 @return 树中最大元素。 @complexity O(log n) @throws std::out_of_range 当树为空时抛出。 */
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

    /** @brief 获取结点数量。 @param 无。 @return 结点个数。 @complexity O(1) @throws 不抛出异常。 */
    int size() const noexcept { return size_; }

    /** @brief 判断树是否为空。 @param 无。 @return 若为空返回 true，否则返回 false。 @complexity O(1) @throws 不抛出异常。 */
    bool empty() const noexcept { return size_ == 0; }

    /** @brief 返回中序遍历字符串。 @param 无。 @return 升序结果字符串。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    std::string inorder_string() const {
        std::ostringstream out;
        bool first = true;
        inorder(root_, out, first);
        return out.str();
    }

    /** @brief 输出中序遍历。 @param label 输出标签。 @return 无。 @complexity O(n) @throws 可能因流输出失败抛出 std::ios_base::failure。 */
    void print_inorder(const std::string& label = "AVL 中序") const {
        std::cout << label << ": ";
        const std::string text = inorder_string();
        if (text.empty()) {
            std::cout << "(empty)";
        } else {
            std::cout << text;
        }
        std::cout << "\n";
    }

private:
    struct Node {
        int value;
        int height;
        Node* left;
        Node* right;

        /** @brief 构造 AVL 结点。 @param v 结点值。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
        explicit Node(int v) : value(v), height(1), left(nullptr), right(nullptr) {}
    };

    Node* root_;
    int size_;

    /** @brief 深拷贝子树。 @param node 原子树根结点。 @return 新子树根结点。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    static Node* clone(Node* node) {
        if (node == nullptr) {
            return nullptr;
        }
        Node* copy = new Node(node->value);
        copy->height = node->height;
        copy->left = clone(node->left);
        copy->right = clone(node->right);
        return copy;
    }

    /** @brief 后序释放子树。 @param node 子树根结点。 @return 无。 @complexity O(n) @throws 不抛出异常。 */
    static void destroy(Node* node) noexcept {
        if (node == nullptr) {
            return;
        }
        // 关键步骤：先释放左右子树，再释放当前结点，避免悬空访问。
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    /** @brief 获取结点高度。 @param node 结点指针。 @return 结点高度，空结点返回 0。 @complexity O(1) @throws 不抛出异常。 */
    static int height(Node* node) noexcept {
        return node == nullptr ? 0 : node->height;
    }

    /** @brief 更新结点高度。 @param node 待更新结点。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    static void update_height(Node* node) noexcept {
        if (node != nullptr) {
            node->height = std::max(height(node->left), height(node->right)) + 1;
        }
    }

    /** @brief 获取平衡因子。 @param node 结点指针。 @return 左高减右高的差值。 @complexity O(1) @throws 不抛出异常。 */
    static int balance_factor(Node* node) noexcept {
        return node == nullptr ? 0 : height(node->left) - height(node->right);
    }

    /** @brief 执行右旋。 @param y 失衡子树根。 @return 旋转后的新根。 @complexity O(1) @throws 不抛出异常。 */
    static Node* rotate_right(Node* y) noexcept {
        Node* x = y->left;
        Node* t2 = x->right;

        // 关键步骤：将 x 提升为新的根，原根 y 挂到 x 的右侧。
        x->right = y;
        y->left = t2;

        // 关键步骤：结构变化后必须先更新较低层结点，再更新较高层结点。
        update_height(y);
        update_height(x);
        return x;
    }

    /** @brief 执行左旋。 @param x 失衡子树根。 @return 旋转后的新根。 @complexity O(1) @throws 不抛出异常。 */
    static Node* rotate_left(Node* x) noexcept {
        Node* y = x->right;
        Node* t2 = y->left;

        // 关键步骤：将 y 提升为新的根，原根 x 挂到 y 的左侧。
        y->left = x;
        x->right = t2;

        update_height(x);
        update_height(y);
        return y;
    }

    /** @brief 重新平衡子树。 @param node 子树根。 @return 平衡后的新根。 @complexity O(1) @throws 不抛出异常。 */
    static Node* rebalance(Node* node) noexcept {
        if (node == nullptr) {
            return nullptr;
        }
        update_height(node);
        const int balance = balance_factor(node);

        // 边界情况：左子树过高，可能是 LL 或 LR。
        if (balance > 1) {
            if (balance_factor(node->left) < 0) {
                // 关键步骤：LR 先对左孩子左旋，再对当前结点右旋。
                node->left = rotate_left(node->left);
            }
            return rotate_right(node);
        }

        // 边界情况：右子树过高，可能是 RR 或 RL。
        if (balance < -1) {
            if (balance_factor(node->right) > 0) {
                // 关键步骤：RL 先对右孩子右旋，再对当前结点左旋。
                node->right = rotate_right(node->right);
            }
            return rotate_left(node);
        }

        return node;
    }

    /** @brief 在子树中插入值。 @param node 当前子树根。 @param value 待插入值。 @param inserted 记录是否插入成功。 @return 处理后的子树根。 @complexity O(log n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    Node* insert(Node* node, int value, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            ++size_;
            return new Node(value);
        }

        if (value < node->value) {
            node->left = insert(node->left, value, inserted);
        } else if (value > node->value) {
            node->right = insert(node->right, value, inserted);
        } else {
            // 边界情况：本实现不允许重复值。
            inserted = false;
            return node;
        }

        // 关键步骤：递归返回路径上更新高度并做局部旋转。
        return rebalance(node);
    }

    /** @brief 在子树中删除值。 @param node 当前子树根。 @param value 待删除值。 @param removed 记录是否删除成功。 @return 处理后的子树根。 @complexity O(log n) @throws 不抛出异常。 */
    Node* remove(Node* node, int value, bool& removed) {
        if (node == nullptr) {
            removed = false;
            return nullptr;
        }

        if (value < node->value) {
            node->left = remove(node->left, value, removed);
        } else if (value > node->value) {
            node->right = remove(node->right, value, removed);
        } else {
            removed = true;

            // 边界情况：只有 0 或 1 个孩子时，可直接让孩子顶替当前位置。
            if (node->left == nullptr || node->right == nullptr) {
                Node* child = (node->left != nullptr) ? node->left : node->right;
                delete node;
                --size_;
                return child;
            }

            // 关键步骤：双孩子时，用中序后继覆盖，再递归删除后继结点。
            Node* successor = find_min_node(node->right);
            node->value = successor->value;
            bool dummy_removed = false;
            node->right = remove(node->right, successor->value, dummy_removed);
        }

        // 边界情况：删除后子树可能变空，需要先判断。
        if (node == nullptr) {
            return nullptr;
        }

        // 时间复杂度：O(log n)，因为沿根到叶路径更新并旋转。
        return rebalance(node);
    }

    /** @brief 找到最小结点。 @param node 子树根。 @return 最左侧结点。 @complexity O(log n) @throws 不抛出异常。 */
    static Node* find_min_node(Node* node) noexcept {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    /** @brief 中序遍历。 @param node 当前结点。 @param out 输出流。 @param first 是否为首元素。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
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

    /** @brief 检查树是否为空。 @param 无。 @return 无。 @complexity O(1) @throws std::out_of_range 当树为空时抛出。 */
    void check_not_empty() const {
        if (empty()) {
            throw std::out_of_range("空 AVL 树无法执行该操作");
        }
    }

    /** @brief 交换内部状态。 @param other 另一个 AVL 树。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void swap(AVLTree& other) noexcept {
        std::swap(root_, other.root_);
        std::swap(size_, other.size_);
    }
};

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity O(n log n) @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] AVL 插入、删除、拷贝、移动\n";
    AVLTree tree{10, 20, 30, 40, 50, 25};
    tree.print_inorder("初始 AVL 中序");
    std::cout << "是否包含 25：" << (tree.contains(25) ? "是" : "否") << "\n";
    std::cout << "最小值 = " << tree.find_min() << "，最大值 = " << tree.find_max() << "\n";
    std::cout << "删除 40：" << (tree.remove(40) ? "成功" : "失败") << "\n";
    tree.print_inorder("删除后的 AVL 中序");

    AVLTree copied = tree;
    copied.insert(35);
    copied.print_inorder("插入 35 后的副本 AVL");
    tree.print_inorder("原 AVL 应保持不变");

    AVLTree moved = std::move(copied);
    moved.print_inorder("移动构造后的 AVL");
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity O(log n) @throws 传播内部异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 空树、重复插入、单结点删除\n";
    AVLTree tree;
    std::cout << "空树是否为空：" << (tree.empty() ? "是" : "否") << "\n";
    std::cout << "插入 42：" << (tree.insert(42) ? "成功" : "失败") << "\n";
    std::cout << "重复插入 42：" << (tree.insert(42) ? "成功" : "失败") << "\n";
    std::cout << "删除不存在元素 99：" << (tree.remove(99) ? "成功" : "失败") << "\n";
    std::cout << "删除唯一元素 42：" << (tree.remove(42) ? "成功" : "失败") << "\n";
    tree.print_inorder("边界测试后的 AVL");
}

/** @brief 运行异常测试。 @param 无。 @return 无。 @complexity O(1) @throws 不主动抛出，内部异常被捕获。 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 空树最值查询\n";
    try {
        AVLTree tree;
        std::cout << tree.find_min() << "\n";
    } catch (const std::exception& e) {
        std::cout << "捕获到 find_min 异常：" << e.what() << "\n";
    }

    try {
        AVLTree tree;
        std::cout << tree.find_max() << "\n";
    } catch (const std::exception& e) {
        std::cout << "捕获到 find_max 异常：" << e.what() << "\n";
    }
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity O(n log n) @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== AVL 树参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== AVL 树参考实现测试结束 =====\n";
    return 0;
}