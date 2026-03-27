#include <initializer_list>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

/**
 * @file red_black_tree_solution.cpp
 * @brief 红黑树完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | RedBlackTree() | O(1) | 初始化空树 |
 * | RedBlackTree(init) | O(n log n) | 逐个插入并修复性质 |
 * | 拷贝构造 | O(n) | 深拷贝全部结点 |
 * | 移动构造 | O(1) | 接管根指针 |
 * | 拷贝赋值 | O(n) | copy-and-swap |
 * | 移动赋值 | O(1) | 释放旧树后接管 |
 * | 析构 / clear | O(n) | 递归释放整棵树 |
 * | insert / contains / remove | O(log n) | 红黑树高度为 O(log n) |
 * | find_min / find_max | O(log n) | 沿单链向下 |
 * | inorder_string | O(n) | 中序遍历全部结点 |
 */
class RedBlackTree {
public:
    /** @brief 默认构造空红黑树。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    RedBlackTree() : root_(nullptr), size_(0) {}

    /** @brief 使用初始化列表构造红黑树。 @param init 初始化元素序列。 @return 无。 @complexity O(n log n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    RedBlackTree(std::initializer_list<int> init) : RedBlackTree() {
        for (int value : init) {
            insert(value);
        }
    }

    /** @brief 拷贝构造函数。 @param other 被拷贝对象。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    RedBlackTree(const RedBlackTree& other) : root_(clone(other.root_, nullptr)), size_(other.size_) {}

    /** @brief 移动构造函数。 @param other 即将被移动的对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    RedBlackTree(RedBlackTree&& other) noexcept : root_(other.root_), size_(other.size_) {
        other.root_ = nullptr;
        other.size_ = 0;
    }

    /** @brief 拷贝赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    RedBlackTree& operator=(const RedBlackTree& other) {
        if (this == &other) {
            return *this;
        }
        RedBlackTree temp(other);
        swap(temp);
        return *this;
    }

    /** @brief 移动赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(1) @throws 不抛出异常。 */
    RedBlackTree& operator=(RedBlackTree&& other) noexcept {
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
    ~RedBlackTree() { clear(); }

    /** @brief 插入一个值。 @param value 待插入值。 @return 若插入成功返回 true，若已存在返回 false。 @complexity O(log n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    bool insert(int value) {
        Node* parent = nullptr;
        Node* current = root_;

        while (current != nullptr) {
            parent = current;
            if (value < current->value) {
                current = current->left;
            } else if (value > current->value) {
                current = current->right;
            } else {
                // 边界情况：重复值不插入。
                return false;
            }
        }

        Node* node = new Node(value, Color::RED, parent);
        if (parent == nullptr) {
            root_ = node;
        } else if (value < parent->value) {
            parent->left = node;
        } else {
            parent->right = node;
        }
        ++size_;

        // 关键步骤：新插入红结点后，可能违反“红结点不能有红孩子”的性质，需要修复。
        fix_insert(node);
        return true;
    }

    /** @brief 判断值是否存在。 @param value 待查找值。 @return 存在返回 true，否则返回 false。 @complexity O(log n) @throws 不抛出异常。 */
    bool contains(int value) const {
        return find_node(value) != nullptr;
    }

    /** @brief 删除一个值。 @param value 待删除值。 @return 若删除成功返回 true，否则返回 false。 @complexity O(log n) @throws 不抛出异常。 */
    bool remove(int value) {
        Node* z = find_node(value);
        if (z == nullptr) {
            return false;
        }

        Node* y = z;
        Color original_color = y->color;
        Node* x = nullptr;
        Node* x_parent = nullptr;

        if (z->left == nullptr) {
            x = z->right;
            x_parent = z->parent;
            transplant(z, z->right);
        } else if (z->right == nullptr) {
            x = z->left;
            x_parent = z->parent;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            original_color = y->color;
            x = y->right;
            if (y->parent == z) {
                x_parent = y;
                if (x != nullptr) {
                    x->parent = y;
                }
            } else {
                x_parent = y->parent;
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }

            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }

        delete z;
        --size_;

        // 关键步骤：仅当删除了黑结点时，才可能破坏黑高，需要执行删除修复。
        if (original_color == Color::BLACK) {
            fix_remove(x, x_parent);
        }

        if (root_ != nullptr) {
            root_->color = Color::BLACK;
        }
        return true;
    }

    /** @brief 获取最小值。 @param 无。 @return 树中最小元素。 @complexity O(log n) @throws std::out_of_range 当树为空时抛出。 */
    int find_min() const {
        check_not_empty();
        return minimum(root_)->value;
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

    /** @brief 判断是否为空。 @param 无。 @return 若为空返回 true，否则返回 false。 @complexity O(1) @throws 不抛出异常。 */
    bool empty() const noexcept { return size_ == 0; }

    /** @brief 返回中序遍历字符串。 @param 无。 @return 升序字符串表示。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    std::string inorder_string() const {
        std::ostringstream out;
        bool first = true;
        inorder(root_, out, first);
        return out.str();
    }

    /** @brief 输出中序遍历结果。 @param label 输出标签。 @return 无。 @complexity O(n) @throws 可能因流输出失败抛出 std::ios_base::failure。 */
    void print_inorder(const std::string& label = "红黑树中序") const {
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
    enum class Color { RED, BLACK };

    struct Node {
        int value;
        Color color;
        Node* parent;
        Node* left;
        Node* right;

        /** @brief 构造红黑树结点。 @param v 值。 @param c 颜色。 @param p 父结点。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
        Node(int v, Color c, Node* p) : value(v), color(c), parent(p), left(nullptr), right(nullptr) {}
    };

    Node* root_;
    int size_;

    /** @brief 深拷贝子树。 @param node 原子树根。 @param parent 新父结点。 @return 新子树根。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    static Node* clone(Node* node, Node* parent) {
        if (node == nullptr) {
            return nullptr;
        }
        Node* copy = new Node(node->value, node->color, parent);
        copy->left = clone(node->left, copy);
        copy->right = clone(node->right, copy);
        return copy;
    }

    /** @brief 递归释放子树。 @param node 子树根。 @return 无。 @complexity O(n) @throws 不抛出异常。 */
    static void destroy(Node* node) noexcept {
        if (node == nullptr) {
            return;
        }
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    /** @brief 左旋。 @param x 旋转支点。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void rotate_left(Node* x) noexcept {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != nullptr) {
            y->left->parent = x;
        }
        y->parent = x->parent;
        if (x->parent == nullptr) {
            root_ = y;
        } else if (x == x->parent->left) {
            x->parent->left = y;
        } else {
            x->parent->right = y;
        }
        y->left = x;
        x->parent = y;
    }

    /** @brief 右旋。 @param y 旋转支点。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void rotate_right(Node* y) noexcept {
        Node* x = y->left;
        y->left = x->right;
        if (x->right != nullptr) {
            x->right->parent = y;
        }
        x->parent = y->parent;
        if (y->parent == nullptr) {
            root_ = x;
        } else if (y == y->parent->left) {
            y->parent->left = x;
        } else {
            y->parent->right = x;
        }
        x->right = y;
        y->parent = x;
    }

    /** @brief 插入后修复红黑性质。 @param z 新插入结点。 @return 无。 @complexity O(log n) @throws 不抛出异常。 */
    void fix_insert(Node* z) noexcept {
        while (z != root_ && color_of(z->parent) == Color::RED) {
            Node* grandparent = z->parent->parent;
            if (z->parent == grandparent->left) {
                Node* uncle = grandparent->right;
                if (color_of(uncle) == Color::RED) {
                    // 情况 1：叔叔为红，改色并向上继续修复。
                    z->parent->color = Color::BLACK;
                    uncle->color = Color::BLACK;
                    grandparent->color = Color::RED;
                    z = grandparent;
                } else {
                    if (z == z->parent->right) {
                        // 情况 2：转化成直线型，再进入情况 3。
                        z = z->parent;
                        rotate_left(z);
                    }
                    // 情况 3：父红叔黑且当前为直线型，旋转并重新着色。
                    z->parent->color = Color::BLACK;
                    grandparent->color = Color::RED;
                    rotate_right(grandparent);
                }
            } else {
                Node* uncle = grandparent->left;
                if (color_of(uncle) == Color::RED) {
                    z->parent->color = Color::BLACK;
                    uncle->color = Color::BLACK;
                    grandparent->color = Color::RED;
                    z = grandparent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rotate_right(z);
                    }
                    z->parent->color = Color::BLACK;
                    grandparent->color = Color::RED;
                    rotate_left(grandparent);
                }
            }
        }
        // 关键步骤：根结点必须保持为黑色。
        root_->color = Color::BLACK;
    }

    /** @brief 删除后修复红黑性质。 @param x 替代位置的结点。 @param parent x 的父结点。 @return 无。 @complexity O(log n) @throws 不抛出异常。 */
    void fix_remove(Node* x, Node* parent) noexcept {
        while (x != root_ && color_of(x) == Color::BLACK) {
            if (x == (parent != nullptr ? parent->left : nullptr)) {
                Node* w = parent->right;
                if (color_of(w) == Color::RED) {
                    w->color = Color::BLACK;
                    parent->color = Color::RED;
                    rotate_left(parent);
                    w = parent->right;
                }
                if (color_of(w != nullptr ? w->left : nullptr) == Color::BLACK &&
                    color_of(w != nullptr ? w->right : nullptr) == Color::BLACK) {
                    if (w != nullptr) {
                        w->color = Color::RED;
                    }
                    x = parent;
                    parent = x != nullptr ? x->parent : nullptr;
                } else {
                    if (color_of(w != nullptr ? w->right : nullptr) == Color::BLACK) {
                        if (w != nullptr && w->left != nullptr) {
                            w->left->color = Color::BLACK;
                        }
                        if (w != nullptr) {
                            w->color = Color::RED;
                            rotate_right(w);
                        }
                        w = parent->right;
                    }
                    if (w != nullptr) {
                        w->color = parent->color;
                    }
                    parent->color = Color::BLACK;
                    if (w != nullptr && w->right != nullptr) {
                        w->right->color = Color::BLACK;
                    }
                    rotate_left(parent);
                    x = root_;
                    parent = nullptr;
                }
            } else {
                Node* w = parent->left;
                if (color_of(w) == Color::RED) {
                    w->color = Color::BLACK;
                    parent->color = Color::RED;
                    rotate_right(parent);
                    w = parent->left;
                }
                if (color_of(w != nullptr ? w->right : nullptr) == Color::BLACK &&
                    color_of(w != nullptr ? w->left : nullptr) == Color::BLACK) {
                    if (w != nullptr) {
                        w->color = Color::RED;
                    }
                    x = parent;
                    parent = x != nullptr ? x->parent : nullptr;
                } else {
                    if (color_of(w != nullptr ? w->left : nullptr) == Color::BLACK) {
                        if (w != nullptr && w->right != nullptr) {
                            w->right->color = Color::BLACK;
                        }
                        if (w != nullptr) {
                            w->color = Color::RED;
                            rotate_left(w);
                        }
                        w = parent->left;
                    }
                    if (w != nullptr) {
                        w->color = parent->color;
                    }
                    parent->color = Color::BLACK;
                    if (w != nullptr && w->left != nullptr) {
                        w->left->color = Color::BLACK;
                    }
                    rotate_right(parent);
                    x = root_;
                    parent = nullptr;
                }
            }
        }
        if (x != nullptr) {
            x->color = Color::BLACK;
        }
    }

    /** @brief 用一棵子树替换另一棵子树。 @param u 被替换子树根。 @param v 替代子树根。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void transplant(Node* u, Node* v) noexcept {
        if (u->parent == nullptr) {
            root_ = v;
        } else if (u == u->parent->left) {
            u->parent->left = v;
        } else {
            u->parent->right = v;
        }
        if (v != nullptr) {
            v->parent = u->parent;
        }
    }

    /** @brief 查找值对应结点。 @param value 待查找值。 @return 结点指针，不存在返回 nullptr。 @complexity O(log n) @throws 不抛出异常。 */
    Node* find_node(int value) const noexcept {
        Node* current = root_;
        while (current != nullptr) {
            if (value < current->value) {
                current = current->left;
            } else if (value > current->value) {
                current = current->right;
            } else {
                return current;
            }
        }
        return nullptr;
    }

    /** @brief 获取颜色。 @param node 结点指针。 @return 结点颜色，空结点视作黑色。 @complexity O(1) @throws 不抛出异常。 */
    static Color color_of(Node* node) noexcept {
        return node == nullptr ? Color::BLACK : node->color;
    }

    /** @brief 获取最小结点。 @param node 子树根。 @return 最左侧结点。 @complexity O(log n) @throws 不抛出异常。 */
    static Node* minimum(Node* node) noexcept {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    /** @brief 中序遍历。 @param node 当前结点。 @param out 输出流。 @param first 是否首元素。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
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
            throw std::out_of_range("空红黑树无法执行该操作");
        }
    }

    /** @brief 交换内部状态。 @param other 另一个红黑树。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void swap(RedBlackTree& other) noexcept {
        std::swap(root_, other.root_);
        std::swap(size_, other.size_);
    }
};

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity O(n log n) @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 红黑树插入、删除、拷贝、移动\n";
    RedBlackTree tree{7, 3, 18, 10, 22, 8, 11, 26};
    tree.print_inorder("初始红黑树中序");
    std::cout << "是否包含 10：" << (tree.contains(10) ? "是" : "否") << "\n";
    std::cout << "最小值 = " << tree.find_min() << "，最大值 = " << tree.find_max() << "\n";
    std::cout << "删除 18：" << (tree.remove(18) ? "成功" : "失败") << "\n";
    tree.print_inorder("删除后的红黑树中序");

    RedBlackTree copied = tree;
    copied.insert(15);
    copied.print_inorder("插入 15 后的副本红黑树");
    tree.print_inorder("原红黑树应保持不变");

    RedBlackTree moved = std::move(copied);
    moved.print_inorder("移动构造后的红黑树");
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity O(log n) @throws 传播内部异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 空树、重复插入、删除不存在元素\n";
    RedBlackTree tree;
    std::cout << "空树是否为空：" << (tree.empty() ? "是" : "否") << "\n";
    std::cout << "插入 42：" << (tree.insert(42) ? "成功" : "失败") << "\n";
    std::cout << "重复插入 42：" << (tree.insert(42) ? "成功" : "失败") << "\n";
    std::cout << "删除不存在元素 100：" << (tree.remove(100) ? "成功" : "失败") << "\n";
    std::cout << "删除唯一元素 42：" << (tree.remove(42) ? "成功" : "失败") << "\n";
    tree.print_inorder("边界测试后的红黑树");
}

/** @brief 运行异常测试。 @param 无。 @return 无。 @complexity O(1) @throws 不主动抛出，内部异常被捕获。 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 空树最值查询\n";
    try {
        RedBlackTree tree;
        std::cout << tree.find_min() << "\n";
    } catch (const std::exception& e) {
        std::cout << "捕获到 find_min 异常：" << e.what() << "\n";
    }

    try {
        RedBlackTree tree;
        std::cout << tree.find_max() << "\n";
    } catch (const std::exception& e) {
        std::cout << "捕获到 find_max 异常：" << e.what() << "\n";
    }
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity O(n log n) @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== 红黑树参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== 红黑树参考实现测试结束 =====\n";
    return 0;
}