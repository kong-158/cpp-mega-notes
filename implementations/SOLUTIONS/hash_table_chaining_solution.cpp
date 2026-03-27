#include <functional>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

/**
 * @file hash_table_chaining_solution.cpp
 * @brief 链地址法哈希表完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | HashTableChaining() | O(m) | 初始化 m 个空桶 |
 * | HashTableChaining(init) | 平均 O(n) | 平均每次插入 O(1) |
 * | 拷贝构造 | O(n + m) | 深拷贝所有桶和结点 |
 * | 移动构造 | O(1) | 接管桶数组 |
 * | 拷贝赋值 | O(n + m) | copy-and-swap |
 * | 移动赋值 | O(1) | 释放旧资源后接管 |
 * | 析构 / clear | O(n + m) | 释放全部链表结点 |
 * | insert / contains / remove | 平均 O(1)，最坏 O(n) | 取决于冲突情况 |
 * | rehash | O(n + m') | 重新分配并搬运所有元素 |
 * | load_factor / size / empty / bucket_count | O(1) | 直接访问元数据 |
 * | to_string / print_table | O(n + m) | 访问全部桶 |
 */
class HashTableChaining {
public:
    /** @brief 默认构造哈希表。 @param bucket_count 初始桶数。 @return 无。 @complexity O(m) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    explicit HashTableChaining(int bucket_count = 8)
        : buckets_(nullptr), bucket_count_(bucket_count > 0 ? bucket_count : 8), size_(0) {
        buckets_ = new Node*[bucket_count_]{};
    }

    /** @brief 使用初始化列表构造哈希表。 @param init 初始化元素序列。 @return 无。 @complexity 平均 O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    HashTableChaining(std::initializer_list<int> init) : HashTableChaining() {
        for (int value : init) {
            insert(value);
        }
    }

    /** @brief 拷贝构造函数。 @param other 被拷贝对象。 @return 无。 @complexity O(n + m) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    HashTableChaining(const HashTableChaining& other)
        : buckets_(new Node*[other.bucket_count_]{}), bucket_count_(other.bucket_count_), size_(0) {
        for (int i = 0; i < bucket_count_; ++i) {
            Node* current = other.buckets_[i];
            Node** tail = &buckets_[i];
            while (current != nullptr) {
                *tail = new Node(current->value);
                tail = &((*tail)->next);
                current = current->next;
                ++size_;
            }
        }
    }

    /** @brief 移动构造函数。 @param other 即将被移动的对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    HashTableChaining(HashTableChaining&& other) noexcept
        : buckets_(other.buckets_), bucket_count_(other.bucket_count_), size_(other.size_) {
        other.buckets_ = nullptr;
        other.bucket_count_ = 0;
        other.size_ = 0;
    }

    /** @brief 拷贝赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(n + m) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    HashTableChaining& operator=(const HashTableChaining& other) {
        if (this == &other) {
            return *this;
        }
        HashTableChaining temp(other);
        swap(temp);
        return *this;
    }

    /** @brief 移动赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(1) @throws 不抛出异常。 */
    HashTableChaining& operator=(HashTableChaining&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        release_all();
        delete[] buckets_;
        buckets_ = other.buckets_;
        bucket_count_ = other.bucket_count_;
        size_ = other.size_;
        other.buckets_ = nullptr;
        other.bucket_count_ = 0;
        other.size_ = 0;
        return *this;
    }

    /** @brief 析构函数。 @param 无。 @return 无。 @complexity O(n + m) @throws 不抛出异常。 */
    ~HashTableChaining() {
        release_all();
        delete[] buckets_;
    }

    /** @brief 插入一个值。 @param value 待插入值。 @return 若插入成功返回 true，若已存在返回 false。 @complexity 平均 O(1)，最坏 O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    bool insert(int value) {
        if (contains(value)) {
            // 边界情况：本实现不允许重复值。
            return false;
        }

        if (load_factor() > 0.75) {
            // 关键步骤：负载因子过高时扩容，降低链长度，提高平均访问效率。
            rehash(bucket_count_ * 2);
        }

        const int index = bucket_index(value);
        Node* node = new Node(value);
        node->next = buckets_[index];
        buckets_[index] = node;
        ++size_;
        // 时间复杂度：平均 O(1)，因为哈希函数将元素分散到各桶。
        return true;
    }

    /** @brief 判断值是否存在。 @param value 待查找值。 @return 存在返回 true，否则返回 false。 @complexity 平均 O(1)，最坏 O(n) @throws 不抛出异常。 */
    bool contains(int value) const {
        Node* current = buckets_[bucket_index(value)];
        while (current != nullptr) {
            if (current->value == value) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    /** @brief 删除一个值。 @param value 待删除值。 @return 若删除成功返回 true，否则返回 false。 @complexity 平均 O(1)，最坏 O(n) @throws 不抛出异常。 */
    bool remove(int value) {
        const int index = bucket_index(value);
        Node* current = buckets_[index];
        Node* previous = nullptr;

        while (current != nullptr) {
            if (current->value == value) {
                // 关键步骤：单链表删除时要区分删除头结点和中间结点两种情况。
                if (previous == nullptr) {
                    buckets_[index] = current->next;
                } else {
                    previous->next = current->next;
                }
                delete current;
                --size_;
                return true;
            }
            previous = current;
            current = current->next;
        }

        // 边界情况：目标值不存在，返回 false。
        return false;
    }

    /** @brief 清空哈希表。 @param 无。 @return 无。 @complexity O(n + m) @throws 不抛出异常。 */
    void clear() noexcept {
        release_all();
        for (int i = 0; i < bucket_count_; ++i) {
            buckets_[i] = nullptr;
        }
        size_ = 0;
    }

    /** @brief 获取元素数量。 @param 无。 @return 元素个数。 @complexity O(1) @throws 不抛出异常。 */
    int size() const noexcept { return size_; }

    /** @brief 判断是否为空。 @param 无。 @return 若为空返回 true，否则返回 false。 @complexity O(1) @throws 不抛出异常。 */
    bool empty() const noexcept { return size_ == 0; }

    /** @brief 获取桶数量。 @param 无。 @return 当前桶数。 @complexity O(1) @throws 不抛出异常。 */
    int bucket_count() const noexcept { return bucket_count_; }

    /** @brief 获取负载因子。 @param 无。 @return size / bucket_count。 @complexity O(1) @throws 不抛出异常。 */
    double load_factor() const noexcept {
        if (bucket_count_ == 0) {
            return 0.0;
        }
        return static_cast<double>(size_) / static_cast<double>(bucket_count_);
    }

    /** @brief 重新散列。 @param new_bucket_count 新桶数。 @return 无。 @complexity O(n + m') @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    void rehash(int new_bucket_count) {
        if (new_bucket_count <= 0) {
            throw std::invalid_argument("rehash 的桶数必须为正数");
        }

        Node** new_buckets = new Node*[new_bucket_count]{};
        for (int i = 0; i < bucket_count_; ++i) {
            Node* current = buckets_[i];
            while (current != nullptr) {
                Node* next = current->next;
                const int new_index = index_for_value(current->value, new_bucket_count);
                // 关键步骤：头插法搬运结点，无需重新分配每个元素结点。
                current->next = new_buckets[new_index];
                new_buckets[new_index] = current;
                current = next;
            }
            buckets_[i] = nullptr;
        }
        delete[] buckets_;
        buckets_ = new_buckets;
        bucket_count_ = new_bucket_count;
    }

    /** @brief 生成表内容字符串。 @param 无。 @return 每个桶的链表表示。 @complexity O(n + m) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    std::string to_string() const {
        std::ostringstream out;
        for (int i = 0; i < bucket_count_; ++i) {
            out << "bucket[" << i << "]: ";
            Node* current = buckets_[i];
            if (current == nullptr) {
                out << "(empty)";
            }
            while (current != nullptr) {
                out << current->value;
                if (current->next != nullptr) {
                    out << " -> ";
                }
                current = current->next;
            }
            if (i + 1 < bucket_count_) {
                out << '\n';
            }
        }
        return out.str();
    }

    /** @brief 输出哈希表内容。 @param label 输出标签。 @return 无。 @complexity O(n + m) @throws 可能因流输出失败抛出 std::ios_base::failure。 */
    void print_table(const std::string& label = "链地址哈希表") const {
        std::cout << label << " [size=" << size_ << ", buckets=" << bucket_count_ << ", load_factor="
                  << load_factor() << "]\n";
        std::cout << to_string() << "\n";
    }

private:
    struct Node {
        int value;
        Node* next;

        /** @brief 构造链表结点。 @param v 结点值。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
        explicit Node(int v) : value(v), next(nullptr) {}
    };

    Node** buckets_;
    int bucket_count_;
    int size_;

    /** @brief 释放所有桶中的链表结点。 @param 无。 @return 无。 @complexity O(n + m) @throws 不抛出异常。 */
    void release_all() noexcept {
        if (buckets_ == nullptr) {
            return;
        }
        for (int i = 0; i < bucket_count_; ++i) {
            Node* current = buckets_[i];
            while (current != nullptr) {
                Node* next = current->next;
                delete current;
                current = next;
            }
            buckets_[i] = nullptr;
        }
    }

    /** @brief 计算指定值对应桶下标。 @param value 待计算值。 @return 桶下标。 @complexity O(1) @throws 不抛出异常。 */
    int bucket_index(int value) const noexcept {
        return index_for_value(value, bucket_count_);
    }

    /** @brief 按给定桶数计算下标。 @param value 值。 @param bucket_count 桶数。 @return 桶下标。 @complexity O(1) @throws 不抛出异常。 */
    static int index_for_value(int value, int bucket_count) noexcept {
        const std::size_t hashed = std::hash<int>{}(value);
        return static_cast<int>(hashed % static_cast<std::size_t>(bucket_count));
    }

    /** @brief 交换内部状态。 @param other 另一个哈希表。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void swap(HashTableChaining& other) noexcept {
        std::swap(buckets_, other.buckets_);
        std::swap(bucket_count_, other.bucket_count_);
        std::swap(size_, other.size_);
    }
};

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity 平均 O(n) @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 插入、冲突、删除、拷贝与移动\n";
    HashTableChaining table{1, 9, 17, 2, 10, 18};
    table.print_table("初始哈希表");
    std::cout << "是否包含 10：" << (table.contains(10) ? "是" : "否") << "\n";
    std::cout << "插入 26：" << (table.insert(26) ? "成功" : "失败") << "\n";
    std::cout << "删除 9：" << (table.remove(9) ? "成功" : "失败") << "\n";
    table.print_table("修改后的哈希表");

    HashTableChaining copied = table;
    copied.insert(34);
    copied.print_table("插入 34 后的副本哈希表");
    table.print_table("原哈希表应保持不变");

    HashTableChaining moved = std::move(copied);
    moved.print_table("移动构造后的哈希表");
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity 平均 O(1) @throws 传播内部异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 空表、重复插入、删除不存在元素、clear 后复用\n";
    HashTableChaining table;
    std::cout << "空表是否为空：" << (table.empty() ? "是" : "否") << "\n";
    std::cout << "插入 42：" << (table.insert(42) ? "成功" : "失败") << "\n";
    std::cout << "重复插入 42：" << (table.insert(42) ? "成功" : "失败") << "\n";
    std::cout << "删除不存在元素 100：" << (table.remove(100) ? "成功" : "失败") << "\n";
    table.clear();
    std::cout << "clear 后是否为空：" << (table.empty() ? "是" : "否") << "\n";
    table.insert(5);
    table.insert(13);
    table.print_table("clear 后重新插入的哈希表");
}

/** @brief 运行异常测试。 @param 无。 @return 无。 @complexity O(1) @throws 不主动抛出，内部异常被捕获。 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 非法 rehash 参数\n";
    try {
        HashTableChaining table;
        table.rehash(0);
    } catch (const std::exception& e) {
        std::cout << "捕获到 rehash 异常：" << e.what() << "\n";
    }
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity 平均 O(n) @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== 链地址哈希表参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== 链地址哈希表参考实现测试结束 =====\n";
    return 0;
}