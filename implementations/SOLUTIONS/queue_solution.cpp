#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

/**
 * @file queue_solution.cpp
 * @brief 循环数组队列完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | Queue() | O(1) | 初始化空队列 |
 * | Queue(init) | 均摊 O(n) | 依次入队 |
 * | 拷贝构造 | O(n) | 深拷贝逻辑顺序元素 |
 * | 移动构造 | O(1) | 接管底层数组 |
 * | 拷贝赋值 | O(n) | copy-and-swap |
 * | 移动赋值 | O(1) | 释放旧资源后接管 |
 * | 析构 | O(1) | delete[] |
 * | enqueue | 均摊 O(1) | 必要时扩容 |
 * | dequeue / front / back / size / empty | O(1) | 直接按循环下标访问 |
 * | clear | O(1) | 逻辑清空 |
 * | print | O(n) | 按逻辑顺序遍历 |
 */
class Queue {
public:
    /**
     * @brief 默认构造空队列。
     * @param 无。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    Queue() : data_(nullptr), size_(0), capacity_(0), front_index_(0) {}

    /**
     * @brief 使用初始化列表构造队列。
     * @param init 初始化元素序列。
     * @return 无。
     * @complexity 均摊 O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    Queue(std::initializer_list<int> init) : Queue() {
        for (int value : init) {
            enqueue(value);
        }
    }

    /**
     * @brief 拷贝构造函数。
     * @param other 被拷贝对象。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    Queue(const Queue& other)
        : data_(nullptr), size_(other.size_), capacity_(other.capacity_), front_index_(0) {
        if (capacity_ == 0) {
            return;
        }

        data_ = new int[capacity_];
        for (int i = 0; i < size_; ++i) {
            // 关键步骤：按逻辑队列顺序复制，而不是简单复制原物理布局。
            data_[i] = other.data_[other.physical_index(i)];
        }
    }

    /**
     * @brief 移动构造函数。
     * @param other 即将被移动的对象。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    Queue(Queue&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_), front_index_(other.front_index_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
        other.front_index_ = 0;
    }

    /**
     * @brief 拷贝赋值运算符。
     * @param other 赋值来源对象。
     * @return 当前对象引用。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    Queue& operator=(const Queue& other) {
        if (this == &other) {
            return *this;
        }
        Queue temp(other);
        swap(temp);
        return *this;
    }

    /**
     * @brief 移动赋值运算符。
     * @param other 赋值来源对象。
     * @return 当前对象引用。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    Queue& operator=(Queue&& other) noexcept {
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

    /**
     * @brief 析构函数。
     * @param 无。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    ~Queue() {
        delete[] data_;
    }

    /**
     * @brief 将元素加入队尾。
     * @param value 待入队值。
     * @return 无。
     * @complexity 均摊 O(1)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    void enqueue(int value) {
        if (size_ == capacity_) {
            // 边界情况：空间用尽时扩容，并重新整理为从 0 开始的连续布局。
            reserve(capacity_ == 0 ? 4 : capacity_ * 2);
        }

        data_[physical_index(size_)] = value;
        ++size_;
        // 时间复杂度：均摊 O(1)，因为循环数组入队通常只涉及一次下标计算。
    }

    /**
     * @brief 删除队头元素。
     * @param 无。
     * @return 被删除的值。
     * @complexity O(1)
     * @throws std::out_of_range 当队列为空时抛出。
     */
    int dequeue() {
        check_not_empty();
        const int removed = data_[front_index_];
        front_index_ = (front_index_ + 1) % capacity_;
        --size_;

        // 边界情况：逻辑上清空后，把 front_index_ 复位有助于后续理解与调试。
        if (size_ == 0) {
            front_index_ = 0;
        }
        return removed;
    }

    /**
     * @brief 访问队头元素（可修改）。
     * @param 无。
     * @return 队头元素引用。
     * @complexity O(1)
     * @throws std::out_of_range 当队列为空时抛出。
     */
    int& front() {
        check_not_empty();
        return data_[front_index_];
    }

    /**
     * @brief 访问队头元素（只读）。
     * @param 无。
     * @return 队头元素常量引用。
     * @complexity O(1)
     * @throws std::out_of_range 当队列为空时抛出。
     */
    const int& front() const {
        check_not_empty();
        return data_[front_index_];
    }

    /**
     * @brief 访问队尾元素（可修改）。
     * @param 无。
     * @return 队尾元素引用。
     * @complexity O(1)
     * @throws std::out_of_range 当队列为空时抛出。
     */
    int& back() {
        check_not_empty();
        return data_[physical_index(size_ - 1)];
    }

    /**
     * @brief 访问队尾元素（只读）。
     * @param 无。
     * @return 队尾元素常量引用。
     * @complexity O(1)
     * @throws std::out_of_range 当队列为空时抛出。
     */
    const int& back() const {
        check_not_empty();
        return data_[physical_index(size_ - 1)];
    }

    /**
     * @brief 清空队列。
     * @param 无。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    void clear() noexcept {
        size_ = 0;
        front_index_ = 0;
    }

    /**
     * @brief 获取元素个数。
     * @param 无。
     * @return 队列元素数量。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    int size() const noexcept {
        return size_;
    }

    /**
     * @brief 判断队列是否为空。
     * @param 无。
     * @return 为空返回 true，否则返回 false。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    bool empty() const noexcept {
        return size_ == 0;
    }

    /**
     * @brief 输出队列内容。
     * @param label 输出标签。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因流输出失败抛出 std::ios_base::failure。
     */
    void print(const std::string& label = "队列") const {
        std::cout << label << " [size=" << size_ << ", front->back]: ";
        for (int i = 0; i < size_; ++i) {
            std::cout << data_[physical_index(i)];
            if (i + 1 < size_) {
                std::cout << " <- ";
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

    /**
     * @brief 将逻辑下标映射为物理下标。
     * @param logical_index 相对于队头的逻辑偏移。
     * @return 对应物理数组下标。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    int physical_index(int logical_index) const noexcept {
        return (front_index_ + logical_index) % capacity_;
    }

    /**
     * @brief 扩充底层容量并整理数据。
     * @param new_capacity 新容量。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    void reserve(int new_capacity) {
        if (new_capacity <= capacity_) {
            return;
        }

        int* new_data = new int[new_capacity];
        for (int i = 0; i < size_; ++i) {
            new_data[i] = data_[capacity_ == 0 ? 0 : physical_index(i)];
        }

        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
        front_index_ = 0;
    }

    /**
     * @brief 检查队列非空。
     * @param 无。
     * @return 无。
     * @complexity O(1)
     * @throws std::out_of_range 当队列为空时抛出。
     */
    void check_not_empty() const {
        if (empty()) {
            throw std::out_of_range("空队列无法访问元素");
        }
    }

    /**
     * @brief 交换两个队列对象的内部状态。
     * @param other 另一个队列对象。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    void swap(Queue& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
        std::swap(front_index_, other.front_index_);
    }
};

/**
 * @brief 运行正常测试。
 * @param 无。
 * @return 无。
 * @complexity O(n)
 * @throws 传播内部可能出现的异常。
 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 测试循环数组队列的入队、出队、访问首尾、拷贝与移动\n";
    Queue q{1, 2, 3};
    q.enqueue(4);
    q.enqueue(5);
    q.print("入队后的队列");
    std::cout << "当前队头 = " << q.front() << "，当前队尾 = " << q.back() << "\n";
    std::cout << "出队元素 = " << q.dequeue() << "\n";
    q.print("出队后的队列");

    Queue copied = q;
    copied.front() = 99;
    copied.print("修改副本后的队列");
    q.print("原队列应保持不变");

    Queue moved = std::move(copied);
    moved.print("移动构造后的队列");
}

/**
 * @brief 运行边界测试。
 * @param 无。
 * @return 无。
 * @complexity O(n)
 * @throws 传播内部可能出现的异常。
 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 测试空队列、单元素队列与循环使用场景\n";
    Queue q;
    std::cout << "空队列是否为空：" << (q.empty() ? "是" : "否") << "\n";
    q.enqueue(10);
    q.print("单元素队列");
    std::cout << "出队唯一元素 = " << q.dequeue() << "\n";
    std::cout << "删除后是否为空：" << (q.empty() ? "是" : "否") << "\n";

    q.enqueue(1);
    q.enqueue(2);
    q.enqueue(3);
    std::cout << "出队元素 = " << q.dequeue() << "\n";
    q.enqueue(4);
    q.enqueue(5);
    q.print("循环使用后的队列");
}

/**
 * @brief 运行异常测试。
 * @param 无。
 * @return 无。
 * @complexity O(1)
 * @throws 不主动抛出，内部异常均被捕获处理。
 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 测试空队列 dequeue / front / back\n";
    try {
        Queue q;
        q.dequeue();
    } catch (const std::exception& e) {
        std::cout << "捕获到出队异常：" << e.what() << "\n";
    }

    try {
        Queue q;
        std::cout << q.front() << "\n";
    } catch (const std::exception& e) {
        std::cout << "捕获到访问队头异常：" << e.what() << "\n";
    }

    try {
        Queue q;
        std::cout << q.back() << "\n";
    } catch (const std::exception& e) {
        std::cout << "捕获到访问队尾异常：" << e.what() << "\n";
    }
}

/**
 * @brief 程序入口。
 * @param 无。
 * @return 程序退出状态码，成功返回 0。
 * @complexity O(n)
 * @throws 不主动抛出异常。
 */
int main() {
    std::cout << "===== 队列参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== 队列参考实现测试结束 =====\n";
    return 0;
}