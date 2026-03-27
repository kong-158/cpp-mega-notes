#include <functional>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

/**
 * @file hash_table_open_addressing_solution.cpp
 * @brief 开放寻址法哈希表完整参考实现（线性探测）。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | HashTableOpenAddressing() | O(m) | 初始化 m 个槽位 |
 * | HashTableOpenAddressing(init) | 平均 O(n) | 平均每次插入 O(1) |
 * | 拷贝构造 | O(m) | 深拷贝槽位数组 |
 * | 移动构造 | O(1) | 接管槽位数组 |
 * | 拷贝赋值 | O(m) | copy-and-swap |
 * | 移动赋值 | O(1) | 释放旧资源后接管 |
 * | 析构 / clear | O(m) | 重置或释放所有槽位 |
 * | insert / contains / remove | 平均 O(1)，最坏 O(n) | 取决于聚集情况 |
 * | rehash | O(m + n) | 重建更大的槽位数组 |
 * | load_factor / size / empty / capacity | O(1) | 直接访问元数据 |
 * | to_string / print_table | O(m) | 顺序访问所有槽位 |
 */
class HashTableOpenAddressing {
public:
    /** @brief 按给定容量构造开放寻址哈希表。 @param capacity 初始槽位数。 @return 无。 @complexity O(m) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    explicit HashTableOpenAddressing(int capacity = 8)
        : entries_(nullptr), capacity_(capacity > 0 ? capacity : 8), size_(0), occupied_count_(0) {
        // 关键步骤：一次性分配整个槽位数组，便于后续按下标线性探测。
        entries_ = new Entry[capacity_]{};
    }

    /** @brief 使用初始化列表构造哈希表。 @param init 初始化元素序列。 @return 无。 @complexity 平均 O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    HashTableOpenAddressing(std::initializer_list<int> init) : HashTableOpenAddressing() {
        // 关键步骤：复用 insert，统一处理冲突、重复值与扩容逻辑。
        for (int value : init) {
            insert(value);
        }
    }

    /** @brief 拷贝构造函数。 @param other 被拷贝对象。 @return 无。 @complexity O(m) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    HashTableOpenAddressing(const HashTableOpenAddressing& other)
        : entries_(new Entry[other.capacity_]{}), capacity_(other.capacity_), size_(other.size_),
          occupied_count_(other.occupied_count_) {
        // 关键步骤：开放寻址表只需逐槽位复制状态和值，无需逐元素重插。
        for (int i = 0; i < capacity_; ++i) {
            entries_[i] = other.entries_[i];
        }
    }

    /** @brief 移动构造函数。 @param other 即将被移动的对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    HashTableOpenAddressing(HashTableOpenAddressing&& other) noexcept
        : entries_(other.entries_), capacity_(other.capacity_), size_(other.size_), occupied_count_(other.occupied_count_) {
        // 关键步骤：直接接管动态数组指针，避免整表复制。
        other.entries_ = nullptr;
        other.capacity_ = 0;
        other.size_ = 0;
        other.occupied_count_ = 0;
    }

    /** @brief 拷贝赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(m) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    HashTableOpenAddressing& operator=(const HashTableOpenAddressing& other) {
        if (this == &other) {
            // 边界情况：自赋值时直接返回，避免无意义工作。
            return *this;
        }
        HashTableOpenAddressing temp(other);
        swap(temp);
        return *this;
    }

    /** @brief 移动赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(1) @throws 不抛出异常。 */
    HashTableOpenAddressing& operator=(HashTableOpenAddressing&& other) noexcept {
        if (this == &other) {
            // 边界情况：自移动赋值时保持对象不变。
            return *this;
        }
        delete[] entries_;
        entries_ = other.entries_;
        capacity_ = other.capacity_;
        size_ = other.size_;
        occupied_count_ = other.occupied_count_;

        other.entries_ = nullptr;
        other.capacity_ = 0;
        other.size_ = 0;
        other.occupied_count_ = 0;
        return *this;
    }

    /** @brief 析构函数。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    ~HashTableOpenAddressing() {
        // 关键步骤：槽位数组中不含嵌套动态资源，直接 delete[] 即可。
        delete[] entries_;
    }

    /** @brief 插入一个值。 @param value 待插入值。 @return 若插入成功返回 true，若已存在返回 false。 @complexity 平均 O(1)，最坏 O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    bool insert(int value) {
        if (contains(value)) {
            // 边界情况：本实现不允许重复值。
            return false;
        }

        if (capacity_ == 0 || static_cast<double>(occupied_count_ + 1) / static_cast<double>(capacity_) > 0.7) {
            // 关键步骤：开放寻址对装载率很敏感，过高会显著增加探测长度。
            rehash(capacity_ == 0 ? 8 : capacity_ * 2);
        }

        const int index = find_slot_for_insert(value);
        if (entries_[index].state != SlotState::ACTIVE) {
            // 关键步骤：若命中 EMPTY，则说明新占用一个槽位；若命中 DELETED，则复用墓碑槽位。
            if (entries_[index].state == SlotState::EMPTY) {
                ++occupied_count_;
            }
            entries_[index].value = value;
            entries_[index].state = SlotState::ACTIVE;
            ++size_;
            // 时间复杂度：平均 O(1)，因为线性探测通常只扫描少量槽位。
            return true;
        }
        return false;
    }

    /** @brief 判断值是否存在。 @param value 待查找值。 @return 存在返回 true，否则返回 false。 @complexity 平均 O(1)，最坏 O(n) @throws 不抛出异常。 */
    bool contains(int value) const {
        if (capacity_ == 0) {
            return false;
        }

        const int start = index_for_value(value, capacity_);
        for (int step = 0; step < capacity_; ++step) {
            const int index = (start + step) % capacity_;
            if (entries_[index].state == SlotState::EMPTY) {
                // 关键步骤：遇到 EMPTY 才能确定查找失败；DELETED 不能直接停止。
                return false;
            }
            if (entries_[index].state == SlotState::ACTIVE && entries_[index].value == value) {
                return true;
            }
        }
        return false;
    }

    /** @brief 删除一个值。 @param value 待删除值。 @return 若删除成功返回 true，否则返回 false。 @complexity 平均 O(1)，最坏 O(n) @throws 不抛出异常。 */
    bool remove(int value) {
        if (capacity_ == 0) {
            return false;
        }

        const int start = index_for_value(value, capacity_);
        for (int step = 0; step < capacity_; ++step) {
            const int index = (start + step) % capacity_;
            if (entries_[index].state == SlotState::EMPTY) {
                return false;
            }
            if (entries_[index].state == SlotState::ACTIVE && entries_[index].value == value) {
                // 关键步骤：删除时不能改回 EMPTY，否则会截断后续探测链。
                entries_[index].state = SlotState::DELETED;
                --size_;
                return true;
            }
        }
        return false;
    }

    /** @brief 清空哈希表。 @param 无。 @return 无。 @complexity O(m) @throws 不抛出异常。 */
    void clear() noexcept {
        // 关键步骤：逐槽位重置状态，保留容量以便后续继续复用。
        for (int i = 0; i < capacity_; ++i) {
            entries_[i].value = 0;
            entries_[i].state = SlotState::EMPTY;
        }
        size_ = 0;
        occupied_count_ = 0;
    }

    /** @brief 获取元素数量。 @param 无。 @return 元素个数。 @complexity O(1) @throws 不抛出异常。 */
    int size() const noexcept { return size_; }

    /** @brief 判断是否为空。 @param 无。 @return 若为空返回 true，否则返回 false。 @complexity O(1) @throws 不抛出异常。 */
    bool empty() const noexcept { return size_ == 0; }

    /** @brief 获取容量。 @param 无。 @return 当前槽位总数。 @complexity O(1) @throws 不抛出异常。 */
    int capacity() const noexcept { return capacity_; }

    /** @brief 获取负载因子。 @param 无。 @return size / capacity。 @complexity O(1) @throws 不抛出异常。 */
    double load_factor() const noexcept {
        if (capacity_ == 0) {
            return 0.0;
        }
        return static_cast<double>(size_) / static_cast<double>(capacity_);
    }

    /** @brief 重新散列。 @param new_capacity 新容量。 @return 无。 @complexity O(m + n) @throws 若 new_capacity 非法则抛出 std::invalid_argument。 */
    void rehash(int new_capacity) {
        if (new_capacity <= 0) {
            throw std::invalid_argument("rehash 的容量必须为正数");
        }
        if (new_capacity < size_) {
            throw std::invalid_argument("rehash 的容量不能小于当前元素数量");
        }

        HashTableOpenAddressing new_table(new_capacity);
        for (int i = 0; i < capacity_; ++i) {
            if (entries_[i].state == SlotState::ACTIVE) {
                // 关键步骤：重新插入到新表中，让元素按新的容量重新分布。
                new_table.insert(entries_[i].value);
            }
        }
        swap(new_table);
    }

    /** @brief 生成表内容字符串。 @param 无。 @return 每个槽位的文字表示。 @complexity O(m) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    std::string to_string() const {
        std::ostringstream out;
        for (int i = 0; i < capacity_; ++i) {
            out << "slot[" << i << "]: ";
            if (entries_[i].state == SlotState::EMPTY) {
                out << "EMPTY";
            } else if (entries_[i].state == SlotState::DELETED) {
                out << "DELETED";
            } else {
                out << entries_[i].value;
            }
            if (i + 1 < capacity_) {
                out << '\n';
            }
        }
        return out.str();
    }

    /** @brief 输出哈希表内容。 @param label 输出标签。 @return 无。 @complexity O(m) @throws 可能因流输出失败抛出 std::ios_base::failure。 */
    void print_table(const std::string& label = "开放寻址哈希表") const {
        std::cout << label << " [size=" << size_ << ", capacity=" << capacity_ << ", load_factor="
                  << load_factor() << "]\n";
        std::cout << to_string() << "\n";
    }

private:
    enum class SlotState { EMPTY, ACTIVE, DELETED };

    struct Entry {
        int value;
        SlotState state;

        /** @brief 构造槽位。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
        Entry() : value(0), state(SlotState::EMPTY) {}
    };

    Entry* entries_;
    int capacity_;
    int size_;
    int occupied_count_;

    /** @brief 计算给定值在指定容量下的起始槽位。 @param value 待散列值。 @param capacity 容量。 @return 起始槽位下标。 @complexity O(1) @throws 不抛出异常。 */
    static int index_for_value(int value, int capacity) noexcept {
        const std::size_t hashed = std::hash<int>{}(value);
        return static_cast<int>(hashed % static_cast<std::size_t>(capacity));
    }

    /** @brief 为插入操作查找目标槽位。 @param value 待插入值。 @return 可插入的槽位下标。 @complexity 平均 O(1)，最坏 O(n) @throws 若表满则抛出 std::overflow_error。 */
    int find_slot_for_insert(int value) const {
        const int start = index_for_value(value, capacity_);
        int first_deleted = -1;

        for (int step = 0; step < capacity_; ++step) {
            const int index = (start + step) % capacity_;
            if (entries_[index].state == SlotState::ACTIVE && entries_[index].value == value) {
                return index;
            }
            if (entries_[index].state == SlotState::DELETED && first_deleted == -1) {
                // 关键步骤：优先记录首个墓碑，若后面找不到 EMPTY，就回收到这里。
                first_deleted = index;
            }
            if (entries_[index].state == SlotState::EMPTY) {
                return first_deleted != -1 ? first_deleted : index;
            }
        }

        if (first_deleted != -1) {
            return first_deleted;
        }
        throw std::overflow_error("哈希表已满，无法继续插入");
    }

    /** @brief 交换内部状态。 @param other 另一个哈希表。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void swap(HashTableOpenAddressing& other) noexcept {
        std::swap(entries_, other.entries_);
        std::swap(capacity_, other.capacity_);
        std::swap(size_, other.size_);
        std::swap(occupied_count_, other.occupied_count_);
    }
};

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity 平均 O(n) @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 线性探测插入、冲突、删除、拷贝与移动\n";
    HashTableOpenAddressing table{10, 18, 26, 34, 3};
    table.print_table("初始开放寻址表");
    std::cout << "是否包含 26：" << (table.contains(26) ? "是" : "否") << "\n";
    std::cout << "插入 42：" << (table.insert(42) ? "成功" : "失败") << "\n";
    std::cout << "删除 18：" << (table.remove(18) ? "成功" : "失败") << "\n";
    table.print_table("修改后的开放寻址表");

    HashTableOpenAddressing copied = table;
    copied.insert(50);
    copied.print_table("插入 50 后的副本表");
    table.print_table("原表应保持不变");

    HashTableOpenAddressing moved = std::move(copied);
    moved.print_table("移动构造后的表");
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity 平均 O(1) @throws 传播内部异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 空表、重复插入、删除不存在元素、clear 后复用\n";
    HashTableOpenAddressing table(4);
    std::cout << "空表是否为空：" << (table.empty() ? "是" : "否") << "\n";
    std::cout << "插入 7：" << (table.insert(7) ? "成功" : "失败") << "\n";
    std::cout << "重复插入 7：" << (table.insert(7) ? "成功" : "失败") << "\n";
    std::cout << "删除不存在元素 100：" << (table.remove(100) ? "成功" : "失败") << "\n";
    table.clear();
    std::cout << "clear 后是否为空：" << (table.empty() ? "是" : "否") << "\n";
    table.insert(1);
    table.insert(9);
    table.print_table("clear 后重新插入的开放寻址表");
}

/** @brief 运行异常测试。 @param 无。 @return 无。 @complexity O(1) @throws 不主动抛出，内部异常被捕获。 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 非法 rehash 参数\n";
    try {
        HashTableOpenAddressing table{1, 2, 3};
        table.rehash(0);
    } catch (const std::exception& e) {
        std::cout << "捕获到 rehash 异常：" << e.what() << "\n";
    }
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity 平均 O(n) @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== 开放寻址哈希表参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== 开放寻址哈希表参考实现测试结束 =====\n";
    return 0;
}