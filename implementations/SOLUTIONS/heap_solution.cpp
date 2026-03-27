#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

/**
 * @file heap_solution.cpp
 * @brief 最大堆完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | MaxHeap() | O(1) | 初始化空堆 |
 * | MaxHeap(init) | O(n log n) | 依次插入建堆 |
 * | 拷贝构造 | O(n) | 深拷贝底层数组 |
 * | 移动构造 | O(1) | 接管底层资源 |
 * | 拷贝赋值 | O(n) | copy-and-swap |
 * | 移动赋值 | O(1) | 释放旧资源后接管 |
 * | 析构 | O(1) | delete[] |
 * | push | O(log n) | 上滤维护堆性质 |
 * | pop | O(log n) | 下滤维护堆性质 |
 * | top / size / empty | O(1) | 直接访问根或计数 |
 * | clear | O(1) | 逻辑清空 |
 * | print | O(n) | 线性输出数组表示 |
 */
class MaxHeap {
public:
    /** @brief 默认构造空堆。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    MaxHeap() : data_(nullptr), size_(0), capacity_(0) {}

    /** @brief 使用初始化列表构造堆。 @param init 初始化元素序列。 @return 无。 @complexity O(n log n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    MaxHeap(std::initializer_list<int> init) : MaxHeap() {
        for (int value : init) {
            // 关键步骤：依次调用 push，让每个新元素通过上滤回到正确位置。
            push(value);
        }
    }

    /** @brief 拷贝构造函数。 @param other 被拷贝对象。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    MaxHeap(const MaxHeap& other) : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
        if (capacity_ == 0) {
            return;
        }
        data_ = new int[capacity_];
        for (int i = 0; i < size_; ++i) {
            // 关键步骤：堆的数组表示可以直接逐元素复制。
            data_[i] = other.data_[i];
        }
    }

    /** @brief 移动构造函数。 @param other 即将被移动的对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    MaxHeap(MaxHeap&& other) noexcept : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    /** @brief 拷贝赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    MaxHeap& operator=(const MaxHeap& other) {
        if (this == &other) {
            return *this;
        }
        MaxHeap temp(other);
        swap(temp);
        return *this;
    }

    /** @brief 移动赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(1) @throws 不抛出异常。 */
    MaxHeap& operator=(MaxHeap&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
        return *this;
    }

    /** @brief 析构函数。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    ~MaxHeap() { delete[] data_; }

    /** @brief 插入一个元素。 @param value 待插入值。 @return 无。 @complexity O(log n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    void push(int value) {
        if (size_ == capacity_) {
            // 边界情况：容量耗尽时先扩容。
            reserve(capacity_ == 0 ? 4 : capacity_ * 2);
        }
        data_[size_] = value;
        ++size_;
        // 关键步骤：新值插入末尾后，对新结点执行上滤。
        sift_up(size_ - 1);
        // 时间复杂度：O(log n)，因为最多沿堆高向上交换。
    }

    /** @brief 删除并返回堆顶元素。 @param 无。 @return 原堆顶元素值。 @complexity O(log n) @throws std::out_of_range 当堆为空时抛出。 */
    int pop() {
        check_not_empty();
        const int removed = data_[0];
        --size_;
        if (size_ > 0) {
            // 关键步骤：最后一个元素补到根位置，再下滤恢复堆性质。
            data_[0] = data_[size_];
            sift_down(0);
        }
        return removed;
    }

    /** @brief 获取堆顶元素（可修改）。 @param 无。 @return 堆顶元素引用。 @complexity O(1) @throws std::out_of_range 当堆为空时抛出。 */
    int& top() {
        check_not_empty();
        return data_[0];
    }

    /** @brief 获取堆顶元素（只读）。 @param 无。 @return 堆顶元素常量引用。 @complexity O(1) @throws std::out_of_range 当堆为空时抛出。 */
    const int& top() const {
        check_not_empty();
        return data_[0];
    }

    /** @brief 清空堆。 @param 无。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void clear() noexcept { size_ = 0; }

    /** @brief 获取元素数量。 @param 无。 @return 当前元素个数。 @complexity O(1) @throws 不抛出异常。 */
    int size() const noexcept { return size_; }

    /** @brief 判断是否为空。 @param 无。 @return 若为空返回 true，否则返回 false。 @complexity O(1) @throws 不抛出异常。 */
    bool empty() const noexcept { return size_ == 0; }

    /** @brief 输出堆的数组表示。 @param label 输出标签。 @return 无。 @complexity O(n) @throws 可能因流输出失败抛出 std::ios_base::failure。 */
    void print(const std::string& label = "最大堆") const {
        std::cout << label << " [size=" << size_ << ", array]: ";
        for (int i = 0; i < size_; ++i) {
            std::cout << data_[i];
            if (i + 1 < size_) {
                std::cout << ' ';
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

    /** @brief 扩容底层数组。 @param new_capacity 新容量。 @return 无。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    void reserve(int new_capacity) {
        if (new_capacity <= capacity_) {
            return;
        }
        int* new_data = new int[new_capacity];
        for (int i = 0; i < size_; ++i) {
            new_data[i] = data_[i];
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }

    /** @brief 对指定下标执行上滤。 @param index 新元素所在下标。 @return 无。 @complexity O(log n) @throws 不抛出异常。 */
    void sift_up(int index) {
        while (index > 0) {
            const int parent = (index - 1) / 2;
            if (data_[parent] >= data_[index]) {
                break;
            }
            std::swap(data_[parent], data_[index]);
            index = parent;
        }
    }

    /** @brief 对指定下标执行下滤。 @param index 需要下滤的结点下标。 @return 无。 @complexity O(log n) @throws 不抛出异常。 */
    void sift_down(int index) {
        while (true) {
            const int left = index * 2 + 1;
            const int right = index * 2 + 2;
            int largest = index;
            if (left < size_ && data_[left] > data_[largest]) {
                largest = left;
            }
            if (right < size_ && data_[right] > data_[largest]) {
                largest = right;
            }
            // 边界情况：若当前结点已经最大，则下滤结束。
            if (largest == index) {
                break;
            }
            std::swap(data_[index], data_[largest]);
            index = largest;
        }
    }

    /** @brief 检查堆是否非空。 @param 无。 @return 无。 @complexity O(1) @throws std::out_of_range 当堆为空时抛出。 */
    void check_not_empty() const {
        if (empty()) {
            throw std::out_of_range("空堆无法访问或删除堆顶");
        }
    }

    /** @brief 交换两个堆对象的内部状态。 @param other 另一个堆对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void swap(MaxHeap& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }
};

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity O(n log n) @throws 传播内部可能出现的异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 测试插入、删除堆顶、拷贝与移动\n";
    MaxHeap heap{3, 10, 5, 8, 2};
    heap.print("初始化后的堆");
    heap.push(12);
    heap.push(7);
    heap.print("插入后的堆");
    std::cout << "当前堆顶 = " << heap.top() << "\n";
    std::cout << "弹出堆顶 = " << heap.pop() << "\n";
    heap.print("弹出后的堆");
    MaxHeap copied = heap;
    copied.top() = 99;
    copied.print("修改副本堆顶后的堆");
    heap.print("原堆应保持不变");
    MaxHeap moved = std::move(copied);
    moved.print("移动构造后的堆");
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity O(n log n) @throws 传播内部可能出现的异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 测试空堆、单元素堆与 clear\n";
    MaxHeap heap;
    std::cout << "空堆是否为空：" << (heap.empty() ? "是" : "否") << "\n";
    heap.push(42);
    heap.print("单元素堆");
    std::cout << "弹出唯一元素 = " << heap.pop() << "\n";
    std::cout << "弹出后是否为空：" << (heap.empty() ? "是" : "否") << "\n";
    heap.push(1);
    heap.push(100);
    heap.push(50);
    heap.print("重新插入后的堆");
    heap.clear();
    heap.print("clear 之后的堆");
}

/** @brief 运行异常测试。 @param 无。 @return 无。 @complexity O(1) @throws 不主动抛出，内部异常均被捕获处理。 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 测试空堆 top / pop\n";
    try { MaxHeap heap; heap.pop(); } catch (const std::exception& e) { std::cout << "捕获到 pop 异常：" << e.what() << "\n"; }
    try { MaxHeap heap; std::cout << heap.top() << "\n"; } catch (const std::exception& e) { std::cout << "捕获到 top 异常：" << e.what() << "\n"; }
}

/** @brief 程序入口。 @param 无。 @return 程序退出状态码，成功返回 0。 @complexity O(n log n) @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== 堆参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== 堆参考实现测试结束 =====\n";
    return 0;
}
