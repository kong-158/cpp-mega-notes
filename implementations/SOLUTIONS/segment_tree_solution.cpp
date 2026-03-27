#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

/**
 * @file segment_tree_solution.cpp
 * @brief 线段树（区间和）完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | SegmentTree() | O(1) | 创建空树 |
 * | SegmentTree(values) / build_from | O(n) | 自顶向下建树 |
 * | 拷贝构造 | O(n) | 深拷贝树数组与原数组 |
 * | 移动构造 | O(1) | 接管动态数组 |
 * | 拷贝赋值 | O(n) | copy-and-swap |
 * | 移动赋值 | O(1) | 释放旧资源后接管 |
 * | 析构 / clear | O(1) | 释放动态数组 |
 * | query | O(log n) | 访问与区间相交的对数个结点 |
 * | update | O(log n) | 只沿根到叶路径更新 |
 * | size / empty | O(1) | 直接访问元数据 |
 * | to_string / print_tree | O(n) | 输出底层数组与树数组 |
 */
class SegmentTree {
public:
    /** @brief 默认构造空线段树。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    SegmentTree() : tree_(nullptr), data_(nullptr), size_(0), tree_capacity_(0) {}

    /** @brief 用数组构造线段树。 @param values 原始数组。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    explicit SegmentTree(const std::vector<int>& values) : tree_(nullptr), data_(nullptr), size_(0), tree_capacity_(0) {
        build_from(values);
    }

    /** @brief 拷贝构造函数。 @param other 被拷贝对象。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    SegmentTree(const SegmentTree& other)
        : tree_(nullptr), data_(nullptr), size_(other.size_), tree_capacity_(other.tree_capacity_) {
        copy_from(other);
    }

    /** @brief 移动构造函数。 @param other 被移动对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    SegmentTree(SegmentTree&& other) noexcept
        : tree_(other.tree_), data_(other.data_), size_(other.size_), tree_capacity_(other.tree_capacity_) {
        other.tree_ = nullptr;
        other.data_ = nullptr;
        other.size_ = 0;
        other.tree_capacity_ = 0;
    }

    /** @brief 拷贝赋值运算符。 @param other 赋值来源。 @return 当前对象引用。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    SegmentTree& operator=(const SegmentTree& other) {
        if (this == &other) {
            return *this;
        }
        SegmentTree temp(other);
        swap(temp);
        return *this;
    }

    /** @brief 移动赋值运算符。 @param other 赋值来源。 @return 当前对象引用。 @complexity O(1) @throws 不抛出异常。 */
    SegmentTree& operator=(SegmentTree&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        release();
        tree_ = other.tree_;
        data_ = other.data_;
        size_ = other.size_;
        tree_capacity_ = other.tree_capacity_;
        other.tree_ = nullptr;
        other.data_ = nullptr;
        other.size_ = 0;
        other.tree_capacity_ = 0;
        return *this;
    }

    /** @brief 析构函数。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    ~SegmentTree() { release(); }

    /** @brief 根据给定数组重建线段树。 @param values 原始数组。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    void build_from(const std::vector<int>& values) {
        release();
        size_ = static_cast<int>(values.size());
        if (size_ == 0) {
            // 边界情况：空数组允许构造空线段树。
            return;
        }

        tree_capacity_ = size_ * 4;
        data_ = new int[size_];
        tree_ = new long long[tree_capacity_]{};
        for (int i = 0; i < size_; ++i) {
            data_[i] = values[static_cast<std::size_t>(i)];
        }

        // 关键步骤：递归建树，每个结点维护对应区间元素和。
        build_recursive(1, 0, size_ - 1);
        // 时间复杂度：O(n)，因为每个结点只被初始化一次。
    }

    /** @brief 执行单点更新。 @param index 下标。 @param value 新值。 @return 无。 @complexity O(log n) @throws 若下标越界或树为空则抛出异常。 */
    void update(int index, int value) {
        ensure_non_empty();
        validate_index(index);
        data_[index] = value;
        update_recursive(1, 0, size_ - 1, index, value);
    }

    /** @brief 查询闭区间 [left, right] 的区间和。 @param left 左端点。 @param right 右端点。 @return 区间和。 @complexity O(log n) @throws 若区间非法或树为空则抛出异常。 */
    long long query(int left, int right) const {
        ensure_non_empty();
        validate_range(left, right);
        return query_recursive(1, 0, size_ - 1, left, right);
    }

    /** @brief 清空线段树。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void clear() noexcept { release(); }

    /** @brief 获取原数组长度。 @param 无。 @return 数组长度。 @complexity O(1) @throws 不抛出异常。 */
    int size() const noexcept { return size_; }

    /** @brief 判断是否为空。 @param 无。 @return 若没有元素返回 true。 @complexity O(1) @throws 不抛出异常。 */
    bool empty() const noexcept { return size_ == 0; }

    /** @brief 生成线段树概要字符串。 @param 无。 @return 格式化字符串。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    std::string to_string() const {
        std::ostringstream out;
        out << "data: [";
        for (int i = 0; i < size_; ++i) {
            out << data_[i];
            if (i + 1 < size_) {
                out << ", ";
            }
        }
        out << "]\n";
        out << "tree: [";
        for (int i = 1; i < tree_capacity_; ++i) {
            out << tree_[i];
            if (i + 1 < tree_capacity_) {
                out << ", ";
            }
        }
        out << "]";
        return out.str();
    }

    /** @brief 输出线段树信息。 @param label 输出标签。 @return 无。 @complexity O(n) @throws 可能因流输出失败抛出 std::ios_base::failure。 */
    void print_tree(const std::string& label = "SegmentTree") const {
        std::cout << label << " [size=" << size_ << "]\n";
        std::cout << to_string() << "\n";
    }

private:
    long long* tree_;
    int* data_;
    int size_;
    int tree_capacity_;

    /** @brief 递归建树。 @param node 当前树结点下标。 @param left 当前区间左端点。 @param right 当前区间右端点。 @return 无。 @complexity O(n) @throws 不抛出异常。 */
    void build_recursive(int node, int left, int right) {
        if (left == right) {
            tree_[node] = data_[left];
            return;
        }

        const int mid = left + (right - left) / 2;
        build_recursive(node * 2, left, mid);
        build_recursive(node * 2 + 1, mid + 1, right);
        tree_[node] = tree_[node * 2] + tree_[node * 2 + 1];
    }

    /** @brief 递归单点更新。 @param node 当前树结点。 @param left 当前区间左端点。 @param right 当前区间右端点。 @param index 目标下标。 @param value 新值。 @return 无。 @complexity O(log n) @throws 不抛出异常。 */
    void update_recursive(int node, int left, int right, int index, int value) {
        if (left == right) {
            tree_[node] = value;
            return;
        }

        const int mid = left + (right - left) / 2;
        if (index <= mid) {
            update_recursive(node * 2, left, mid, index, value);
        } else {
            update_recursive(node * 2 + 1, mid + 1, right, index, value);
        }
        // 关键步骤：回溯时用左右子区间的新值重新维护当前区间和。
        tree_[node] = tree_[node * 2] + tree_[node * 2 + 1];
    }

    /** @brief 递归区间查询。 @param node 当前树结点。 @param left 当前区间左端点。 @param right 当前区间右端点。 @param query_left 查询左端点。 @param query_right 查询右端点。 @return 区间和。 @complexity O(log n) @throws 不抛出异常。 */
    long long query_recursive(int node, int left, int right, int query_left, int query_right) const {
        if (query_left <= left && right <= query_right) {
            return tree_[node];
        }

        const int mid = left + (right - left) / 2;
        long long result = 0;
        if (query_left <= mid) {
            result += query_recursive(node * 2, left, mid, query_left, query_right);
        }
        if (query_right > mid) {
            result += query_recursive(node * 2 + 1, mid + 1, right, query_left, query_right);
        }
        return result;
    }

    /** @brief 校验下标是否合法。 @param index 数组下标。 @return 无。 @complexity O(1) @throws 若越界则抛出 std::out_of_range。 */
    void validate_index(int index) const {
        if (index < 0 || index >= size_) {
            throw std::out_of_range("线段树下标越界");
        }
    }

    /** @brief 校验查询区间是否合法。 @param left 左端点。 @param right 右端点。 @return 无。 @complexity O(1) @throws 若区间非法则抛出 std::out_of_range。 */
    void validate_range(int left, int right) const {
        if (left < 0 || right < 0 || left >= size_ || right >= size_ || left > right) {
            throw std::out_of_range("线段树查询区间非法");
        }
    }

    /** @brief 确保当前线段树非空。 @param 无。 @return 无。 @complexity O(1) @throws 若树为空则抛出 std::logic_error。 */
    void ensure_non_empty() const {
        if (empty()) {
            throw std::logic_error("线段树为空，无法执行该操作");
        }
    }

    /** @brief 深拷贝另一线段树。 @param other 来源对象。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    void copy_from(const SegmentTree& other) {
        if (other.size_ == 0) {
            return;
        }
        data_ = new int[other.size_];
        tree_ = new long long[other.tree_capacity_];
        for (int i = 0; i < other.size_; ++i) {
            data_[i] = other.data_[i];
        }
        for (int i = 0; i < other.tree_capacity_; ++i) {
            tree_[i] = other.tree_[i];
        }
    }

    /** @brief 释放动态数组。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void release() noexcept {
        delete[] tree_;
        delete[] data_;
        tree_ = nullptr;
        data_ = nullptr;
        size_ = 0;
        tree_capacity_ = 0;
    }

    /** @brief 交换内部状态。 @param other 另一个对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void swap(SegmentTree& other) noexcept {
        std::swap(tree_, other.tree_);
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(tree_capacity_, other.tree_capacity_);
    }
};

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity O(n log n) @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 建树、区间查询、单点更新、拷贝与移动\n";
    SegmentTree tree({2, 1, 5, 3, 4, 7});
    tree.print_tree("初始线段树");
    std::cout << "query(1,4) = " << tree.query(1, 4) << "\n";
    tree.update(2, 10);
    std::cout << "update(2,10) 后 query(1,4) = " << tree.query(1, 4) << "\n";
    tree.print_tree("更新后的线段树");

    SegmentTree copied = tree;
    copied.update(0, 100);
    copied.print_tree("副本更新后的线段树");
    tree.print_tree("原线段树应保持不变");

    SegmentTree moved = std::move(copied);
    moved.print_tree("移动构造后的线段树");
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity O(log n) @throws 传播内部异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 空树、单元素树、全区间查询、clear 后复用\n";
    SegmentTree tree;
    std::cout << "默认构造是否为空：" << (tree.empty() ? "是" : "否") << "\n";
    tree.build_from({42});
    std::cout << "单元素 query(0,0) = " << tree.query(0, 0) << "\n";
    tree.update(0, 99);
    std::cout << "单元素更新后 query(0,0) = " << tree.query(0, 0) << "\n";
    tree.clear();
    std::cout << "clear 后是否为空：" << (tree.empty() ? "是" : "否") << "\n";
    tree.build_from({1, 2, 3, 4});
    std::cout << "全区间 query(0,3) = " << tree.query(0, 3) << "\n";
}

/** @brief 运行异常测试。 @param 无。 @return 无。 @complexity O(1) @throws 不主动抛出，内部异常被捕获。 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 空树查询与非法区间/下标\n";
    try {
        SegmentTree tree;
        tree.query(0, 0);
    } catch (const std::exception& e) {
        std::cout << "捕获到空树异常：" << e.what() << "\n";
    }

    try {
        SegmentTree tree({1, 2, 3});
        tree.query(2, 1);
    } catch (const std::exception& e) {
        std::cout << "捕获到区间异常：" << e.what() << "\n";
    }

    try {
        SegmentTree tree({1, 2, 3});
        tree.update(5, 10);
    } catch (const std::exception& e) {
        std::cout << "捕获到下标异常：" << e.what() << "\n";
    }
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity O(n log n) @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== 线段树参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== 线段树参考实现测试结束 =====\n";
    return 0;
}