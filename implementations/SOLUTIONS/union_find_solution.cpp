#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

/**
 * @file union_find_solution.cpp
 * @brief 并查集（Union-Find / DSU）完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | UnionFind() / UnionFind(n) | O(n) | 初始化 parent/rank/size 数组 |
 * | 拷贝构造 | O(n) | 深拷贝内部数组 |
 * | 移动构造 | O(1) | 接管数组资源 |
 * | 拷贝赋值 | O(n) | copy-and-swap |
 * | 移动赋值 | O(1) | 释放旧资源后接管 |
 * | 析构 / reset | O(n) | 构造或重置数组 |
 * | find / unite / connected | 近似 O(α(n)) | 路径压缩 + 按秩合并 |
 * | component_size | 近似 O(α(n)) | 先 find 再读根大小 |
 * | to_string / print | O(n α(n)) | 逐元素求根输出 |
 */
class UnionFind {
public:
    /** @brief 构造指定元素个数的并查集。 @param n 元素数量。 @return 无。 @complexity O(n) @throws 若 n 为负数则抛出 std::invalid_argument。 */
    explicit UnionFind(int n = 0)
        : parent_(nullptr), rank_(nullptr), set_size_(nullptr), count_(n), components_(n) {
        if (n < 0) {
            throw std::invalid_argument("元素数量不能为负数");
        }
        allocate_and_initialize(n);
    }

    /** @brief 拷贝构造函数。 @param other 被拷贝对象。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    UnionFind(const UnionFind& other)
        : parent_(nullptr), rank_(nullptr), set_size_(nullptr), count_(other.count_), components_(other.components_) {
        allocate_and_copy(other);
    }

    /** @brief 移动构造函数。 @param other 被移动对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    UnionFind(UnionFind&& other) noexcept
        : parent_(other.parent_), rank_(other.rank_), set_size_(other.set_size_), count_(other.count_), components_(other.components_) {
        other.parent_ = nullptr;
        other.rank_ = nullptr;
        other.set_size_ = nullptr;
        other.count_ = 0;
        other.components_ = 0;
    }

    /** @brief 拷贝赋值运算符。 @param other 赋值来源。 @return 当前对象引用。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    UnionFind& operator=(const UnionFind& other) {
        if (this == &other) {
            return *this;
        }
        UnionFind temp(other);
        swap(temp);
        return *this;
    }

    /** @brief 移动赋值运算符。 @param other 赋值来源。 @return 当前对象引用。 @complexity O(1) @throws 不抛出异常。 */
    UnionFind& operator=(UnionFind&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        release();
        parent_ = other.parent_;
        rank_ = other.rank_;
        set_size_ = other.set_size_;
        count_ = other.count_;
        components_ = other.components_;
        other.parent_ = nullptr;
        other.rank_ = nullptr;
        other.set_size_ = nullptr;
        other.count_ = 0;
        other.components_ = 0;
        return *this;
    }

    /** @brief 析构函数。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    ~UnionFind() { release(); }

    /** @brief 查找元素所在集合的根。 @param x 目标元素编号。 @return 根编号。 @complexity 近似 O(α(n)) @throws 若编号越界则抛出 std::out_of_range。 */
    int find(int x) {
        validate_index(x);
        if (parent_[x] != x) {
            // 关键步骤：路径压缩让访问路径上的结点直接挂到根上，降低后续查找成本。
            parent_[x] = find(parent_[x]);
        }
        return parent_[x];
    }

    /** @brief 合并两个元素所在集合。 @param a 第一个元素。 @param b 第二个元素。 @return 若原本属于不同集合并成功合并则返回 true，否则返回 false。 @complexity 近似 O(α(n)) @throws 若编号越界则抛出 std::out_of_range。 */
    bool unite(int a, int b) {
        int root_a = find(a);
        int root_b = find(b);
        if (root_a == root_b) {
            // 边界情况：若已在同一集合中，直接返回 false。
            return false;
        }

        // 关键步骤：按秩合并，把更矮的树挂到更高的树下，避免退化成链。
        if (rank_[root_a] < rank_[root_b]) {
            std::swap(root_a, root_b);
        }
        parent_[root_b] = root_a;
        set_size_[root_a] += set_size_[root_b];
        if (rank_[root_a] == rank_[root_b]) {
            ++rank_[root_a];
        }
        --components_;
        // 时间复杂度：近似 O(α(n))，因为路径压缩与按秩合并共同保证极低摊还代价。
        return true;
    }

    /** @brief 判断两个元素是否连通。 @param a 第一个元素。 @param b 第二个元素。 @return 若属于同一集合返回 true，否则返回 false。 @complexity 近似 O(α(n)) @throws 若编号越界则抛出 std::out_of_range。 */
    bool connected(int a, int b) { return find(a) == find(b); }

    /** @brief 获取某元素所在连通块大小。 @param x 目标元素编号。 @return 连通块大小。 @complexity 近似 O(α(n)) @throws 若编号越界则抛出 std::out_of_range。 */
    int component_size(int x) { return set_size_[find(x)]; }

    /** @brief 重置为 n 个互不连通的单元素集合。 @param n 新元素数量。 @return 无。 @complexity O(n) @throws 若 n 为负数则抛出 std::invalid_argument。 */
    void reset(int n) {
        if (n < 0) {
            throw std::invalid_argument("元素数量不能为负数");
        }
        release();
        count_ = n;
        components_ = n;
        allocate_and_initialize(n);
    }

    /** @brief 获取元素总数。 @param 无。 @return 元素总数。 @complexity O(1) @throws 不抛出异常。 */
    int size() const noexcept { return count_; }

    /** @brief 获取当前连通块个数。 @param 无。 @return 连通块个数。 @complexity O(1) @throws 不抛出异常。 */
    int components() const noexcept { return components_; }

    /** @brief 判断结构是否为空。 @param 无。 @return 若元素数为 0 返回 true。 @complexity O(1) @throws 不抛出异常。 */
    bool empty() const noexcept { return count_ == 0; }

    /** @brief 将内部 parent 信息格式化输出。 @param 无。 @return 字符串结果。 @complexity O(n α(n)) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    std::string to_string() {
        std::ostringstream out;
        out << "index:  ";
        for (int i = 0; i < count_; ++i) {
            out << i;
            if (i + 1 < count_) {
                out << ' ';
            }
        }
        out << "\nroot:   ";
        for (int i = 0; i < count_; ++i) {
            out << find(i);
            if (i + 1 < count_) {
                out << ' ';
            }
        }
        out << "\nparent: ";
        for (int i = 0; i < count_; ++i) {
            out << parent_[i];
            if (i + 1 < count_) {
                out << ' ';
            }
        }
        return out.str();
    }

    /** @brief 输出并查集概要。 @param label 输出标签。 @return 无。 @complexity O(n α(n)) @throws 可能因流输出失败抛出 std::ios_base::failure。 */
    void print(const std::string& label = "UnionFind") {
        std::cout << label << " [size=" << count_ << ", components=" << components_ << "]\n";
        std::cout << to_string() << "\n";
    }

private:
    int* parent_;
    int* rank_;
    int* set_size_;
    int count_;
    int components_;

    /** @brief 分配并初始化数组。 @param n 元素数量。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    void allocate_and_initialize(int n) {
        if (n == 0) {
            parent_ = nullptr;
            rank_ = nullptr;
            set_size_ = nullptr;
            return;
        }

        parent_ = new int[n];
        rank_ = new int[n];
        set_size_ = new int[n];
        for (int i = 0; i < n; ++i) {
            parent_[i] = i;
            rank_[i] = 0;
            set_size_[i] = 1;
        }
    }

    /** @brief 深拷贝另一对象内部数组。 @param other 来源对象。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    void allocate_and_copy(const UnionFind& other) {
        if (other.count_ == 0) {
            parent_ = nullptr;
            rank_ = nullptr;
            set_size_ = nullptr;
            return;
        }

        parent_ = new int[other.count_];
        rank_ = new int[other.count_];
        set_size_ = new int[other.count_];
        for (int i = 0; i < other.count_; ++i) {
            parent_[i] = other.parent_[i];
            rank_[i] = other.rank_[i];
            set_size_[i] = other.set_size_[i];
        }
    }

    /** @brief 释放所有动态数组。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void release() noexcept {
        delete[] parent_;
        delete[] rank_;
        delete[] set_size_;
        parent_ = nullptr;
        rank_ = nullptr;
        set_size_ = nullptr;
    }

    /** @brief 校验元素编号是否合法。 @param x 元素编号。 @return 无。 @complexity O(1) @throws 若越界则抛出 std::out_of_range。 */
    void validate_index(int x) const {
        if (x < 0 || x >= count_) {
            throw std::out_of_range("并查集元素编号越界");
        }
    }

    /** @brief 交换内部状态。 @param other 另一个对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void swap(UnionFind& other) noexcept {
        std::swap(parent_, other.parent_);
        std::swap(rank_, other.rank_);
        std::swap(set_size_, other.set_size_);
        std::swap(count_, other.count_);
        std::swap(components_, other.components_);
    }
};

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity 近似 O(α(n)) @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 合并、查询、连通块大小、拷贝与移动\n";
    UnionFind uf(8);
    uf.unite(0, 1);
    uf.unite(1, 2);
    uf.unite(3, 4);
    uf.unite(5, 6);
    uf.print("合并后的并查集");
    std::cout << "0 和 2 是否连通：" << (uf.connected(0, 2) ? "是" : "否") << "\n";
    std::cout << "3 所在集合大小：" << uf.component_size(3) << "\n";

    UnionFind copied = uf;
    copied.unite(2, 3);
    copied.print("副本继续合并后的状态");
    uf.print("原并查集应保持不变");

    UnionFind moved = std::move(copied);
    moved.print("移动构造后的并查集");
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity 近似 O(α(n)) @throws 传播内部异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 空结构、重复合并、单元素集合、reset 后复用\n";
    UnionFind uf;
    std::cout << "默认构造是否为空：" << (uf.empty() ? "是" : "否") << "\n";
    uf.reset(3);
    std::cout << "合并 (0,1)：" << (uf.unite(0, 1) ? "成功" : "失败") << "\n";
    std::cout << "重复合并 (0,1)：" << (uf.unite(0, 1) ? "成功" : "失败") << "\n";
    std::cout << "元素 2 所在集合大小：" << uf.component_size(2) << "\n";
    uf.reset(5);
    uf.unite(3, 4);
    uf.print("reset 后复用的并查集");
}

/** @brief 运行异常测试。 @param 无。 @return 无。 @complexity O(1) @throws 不主动抛出，内部异常被捕获。 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 非法编号与非法规模\n";
    try {
        UnionFind uf(4);
        uf.find(10);
    } catch (const std::exception& e) {
        std::cout << "捕获到 find 异常：" << e.what() << "\n";
    }

    try {
        UnionFind uf;
        uf.reset(-1);
    } catch (const std::exception& e) {
        std::cout << "捕获到 reset 异常：" << e.what() << "\n";
    }
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity 近似 O(n α(n)) @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== 并查集参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== 并查集参考实现测试结束 =====\n";
    return 0;
}