#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

/**
 * @file deque_solution.cpp
 * @brief 双端队列（循环动态数组）完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | Deque() | O(1) | 初始化空双端队列 |
 * | Deque(init) | 均摊 O(n) | 依次尾插初始化 |
 * | 拷贝构造 | O(n) | 按逻辑顺序深拷贝 |
 * | 移动构造 | O(1) | 接管底层循环数组 |
 * | 拷贝赋值 | O(n) | copy-and-swap |
 * | 移动赋值 | O(1) | 释放旧资源后接管 |
 * | 析构 | O(1) | delete[] |
 * | push_front / push_back | 均摊 O(1) | 必要时扩容 |
 * | pop_front / pop_back / front / back / size / empty | O(1) | 直接下标映射 |
 * | clear | O(1) | 逻辑清空 |
 * | print | O(n) | 按逻辑顺序遍历 |
 */
class Deque {
public:
    /** @brief 默认构造空双端队列。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    Deque() : data_(nullptr), size_(0), capacity_(0), front_index_(0) {}

    /** @brief 使用初始化列表构造双端队列。 @param init 初始化元素序列。 @return 无。 @complexity 均摊 O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    Deque(std::initializer_list<int> init) : Deque() {
        for (int value : init) {
            // 关键步骤：按给定顺序尾插，保证逻辑顺序与初始化列表一致。
            push_back(value);
        }
    }

    /** @brief 拷贝构造函数。 @param other 被拷贝对象。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    Deque(const Deque& other) : data_(nullptr), size_(other.size_), capacity_(other.capacity_), front_index_(0) {
        if (capacity_ == 0) {
            // 边界情况：拷贝空容器时无需分配空间。
            return;
        }
        data_ = new int[capacity_];
        for (int i = 0; i < size_; ++i) {
            // 关键步骤：按照逻辑顺序复制，而不是照搬环状物理布局。
            data_[i] = other.data_[other.physical_index(i)];
        }
        // 时间复杂度：O(n)，因为需要逐个复制所有逻辑元素。
    }

    /** @brief 移动构造函数。 @param other 即将被移动的对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    Deque(Deque&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_), front_index_(other.front_index_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
        other.front_index_ = 0;
    }

    /** @brief 拷贝赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    Deque& operator=(const Deque& other) {
        if (this == &other) {
            return *this;
        }
        Deque temp(other);
        swap(temp);
        return *this;
    }

    /** @brief 移动赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(1) @throws 不抛出异常。 */
    Deque& operator=(Deque&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        front_index_ = other.front_index_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
        other.front_index_ = 0;
        return *this;
    }

    /** @brief 析构函数。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    ~Deque() { delete[] data_; }

    /** @brief 在队头插入元素。 @param value 待插入元素。 @return 无。 @complexity 均摊 O(1) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    void push_front(int value) {
        ensure_capacity_for_insert();
        // 关键步骤：队头前移一个位置；需要通过取模处理数组回绕。
        front_index_ = (front_index_ - 1 + capacity_) % capacity_;
        data_[front_index_] = value;
        ++size_;
        // 时间复杂度：均摊 O(1)，因为通常只进行常数次操作。
    }

    /** @brief 在队尾插入元素。 @param value 待插入元素。 @return 无。 @complexity 均摊 O(1) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    void push_back(int value) {
        ensure_capacity_for_insert();
        data_[physical_index(size_)] = value;
        ++size_;
        // 时间复杂度：均摊 O(1)，扩容不会在每次插入都发生。
    }

    /** @brief 删除并返回队头元素。 @param 无。 @return 原队头元素值。 @complexity O(1) @throws std::out_of_range 当双端队列为空时抛出。 */
    int pop_front() {
        check_not_empty();
        const int removed = data_[front_index_];
        front_index_ = (front_index_ + 1) % capacity_;
        --size_;
        // 边界情况：删空后将 front_index_ 复位，便于调试和后续理解。
        if (size_ == 0) {
            front_index_ = 0;
        }
        return removed;
    }

    /** @brief 删除并返回队尾元素。 @param 无。 @return 原队尾元素值。 @complexity O(1) @throws std::out_of_range 当双端队列为空时抛出。 */
    int pop_back() {
        check_not_empty();
        const int removed = data_[physical_index(size_ - 1)];
        --size_;
        if (size_ == 0) {
            // 边界情况：最后一个元素删除后复位 front_index_。
            front_index_ = 0;
        }
        return removed;
    }

    /** @brief 访问队头元素（可修改）。 @param 无。 @return 队头元素引用。 @complexity O(1) @throws std::out_of_range 当双端队列为空时抛出。 */
    int& front() {
        check_not_empty();
        return data_[front_index_];
    }

    /** @brief 访问队头元素（只读）。 @param 无。 @return 队头元素常量引用。 @complexity O(1) @throws std::out_of_range 当双端队列为空时抛出。 */
    const int& front() const {
        check_not_empty();
        return data_[front_index_];
    }

    /** @brief 访问队尾元素（可修改）。 @param 无。 @return 队尾元素引用。 @complexity O(1) @throws std::out_of_range 当双端队列为空时抛出。 */
    int& back() {
        check_not_empty();
        return data_[physical_index(size_ - 1)];
    }

    /** @brief 访问队尾元素（只读）。 @param 无。 @return 队尾元素常量引用。 @complexity O(1) @throws std::out_of_range 当双端队列为空时抛出。 */
    const int& back() const {
        check_not_empty();
        return data_[physical_index(size_ - 1)];
    }

    /** @brief 清空双端队列。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void clear() noexcept {
        size_ = 0;
        front_index_ = 0;
    }

    /** @brief 获取元素个数。 @param 无。 @return 当前元素数量。 @complexity O(1) @throws 不抛出异常。 */
    int size() const noexcept { return size_; }

    /** @brief 判断是否为空。 @param 无。 @return 若为空返回 true，否则返回 false。 @complexity O(1) @throws 不抛出异常。 */
    bool empty() const noexcept { return size_ == 0; }

    /** @brief 输出双端队列内容。 @param label 输出标签。 @return 无。 @complexity O(n) @throws 可能因流输出失败抛出 std::ios_base::failure。 */
    void print(const std::string& label = "双端队列") const {
        std::cout << label << " [size=" << size_ << ", front->back]: ";
        for (int i = 0; i < size_; ++i) {
            std::cout << data_[physical_index(i)];
            if (i + 1 < size_) {
                std::cout << " <-> ";
            }
        }
        if (size_ == 0) {
            std::cout << "(empty)";
        }
        std::cout << "\n";
    }

private:
    int* data_;
    int size_;
    int capacity_;
    int front_index_;

    /** @brief 将逻辑下标映射为物理下标。 @param logical_index 相对队头的逻辑偏移。 @return 底层数组中的真实下标。 @complexity O(1) @throws 不抛出异常。 */
    int physical_index(int logical_index) const noexcept { return (front_index_ + logical_index) % capacity_; }

    /** @brief 为插入操作确保容量足够。 @param 无。 @return 无。 @complexity 均摊 O(1) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    void ensure_capacity_for_insert() {
        if (size_ == capacity_) {
            reserve(capacity_ == 0 ? 4 : capacity_ * 2);
        }
    }

    /** @brief 扩容并整理底层布局。 @param new_capacity 新容量。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    void reserve(int new_capacity) {
        if (new_capacity <= capacity_) {
            return;
        }
        int* new_data = new int[new_capacity];
        for (int i = 0; i < size_; ++i) {
            // 关键步骤：按逻辑顺序搬运到新数组连续区间 [0, size_)。
            new_data[i] = data_[physical_index(i)];
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
        front_index_ = 0;
        // 时间复杂度：O(n)，因为需要复制全部已有元素。
    }

    /** @brief 检查容器是否非空。 @param 无。 @return 无。 @complexity O(1) @throws std::out_of_range 当容器为空时抛出。 */
    void check_not_empty() const {
        if (empty()) {
            throw std::out_of_range("空双端队列无法访问或删除元素");
        }
    }

    /** @brief 交换两个对象的内部状态。 @param other 另一个双端队列对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void swap(Deque& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
        std::swap(front_index_, other.front_index_);
    }
};

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity O(n) @throws 传播内部可能出现的异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 测试双端插入删除、首尾访问、拷贝与移动\n";
    Deque dq{2, 3, 4};
    dq.push_front(1);
    dq.push_back(5);
    dq.print("双端插入后的队列");
    std::cout << "当前队头 = " << dq.front() << "，当前队尾 = " << dq.back() << "\n";
    std::cout << "pop_front = " << dq.pop_front() << "\n";
    std::cout << "pop_back = " << dq.pop_back() << "\n";
    dq.print("双端删除后的队列");
    Deque copied = dq;
    copied.front() = 99;
    copied.print("修改副本后的双端队列");
    dq.print("原双端队列应保持不变");
    Deque moved = std::move(copied);
    moved.print("移动构造后的双端队列");
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity O(n) @throws 传播内部可能出现的异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 测试空容器、单元素、回绕场景\n";
    Deque dq;
    std::cout << "空双端队列是否为空：" << (dq.empty() ? "是" : "否") << "\n";
    dq.push_back(10);
    dq.print("单元素双端队列");
    std::cout << "删除唯一元素 = " << dq.pop_front() << "\n";
    std::cout << "删除后是否为空：" << (dq.empty() ? "是" : "否") << "\n";
    dq.push_back(1);
    dq.push_back(2);
    dq.push_back(3);
    std::cout << "先 pop_front = " << dq.pop_front() << "\n";
    dq.push_front(0);
    dq.push_back(4);
    dq.print("发生回绕后的双端队列");
}

/** @brief 运行异常测试。 @param 无。 @return 无。 @complexity O(1) @throws 不主动抛出，内部异常均被捕获处理。 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 测试空双端队列的访问与删除\n";
    try { Deque dq; dq.pop_front(); } catch (const std::exception& e) { std::cout << "捕获到 pop_front 异常：" << e.what() << "\n"; }
    try { Deque dq; dq.pop_back(); } catch (const std::exception& e) { std::cout << "捕获到 pop_back 异常：" << e.what() << "\n"; }
    try { Deque dq; std::cout << dq.front() << "\n"; } catch (const std::exception& e) { std::cout << "捕获到 front 异常：" << e.what() << "\n"; }
}

/** @brief 程序入口。 @param 无。 @return 程序退出状态码，成功返回 0。 @complexity O(n) @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== 双端队列参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== 双端队列参考实现测试结束 =====\n";
    return 0;
}
