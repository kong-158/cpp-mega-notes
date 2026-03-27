#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

/**
 * @file stack_solution.cpp
 * @brief 顺序栈完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | Stack() | O(1) | 初始化空栈 |
 * | Stack(init) | 均摊 O(n) | 按顺序压栈 |
 * | 拷贝构造 | O(n) | 深拷贝底层数组 |
 * | 移动构造 | O(1) | 接管动态数组 |
 * | 拷贝赋值 | O(n) | copy-and-swap |
 * | 移动赋值 | O(1) | 释放旧资源后接管 |
 * | 析构 | O(1) | delete[] |
 * | push | 均摊 O(1) | 必要时扩容 |
 * | pop / top / size / empty | O(1) | 直接访问栈顶或计数 |
 * | clear | O(1) | 逻辑清空 |
 * | print | O(n) | 遍历输出 |
 */
class Stack {
public:
    /**
     * @brief 默认构造空栈。
     * @param 无。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    Stack() : data_(nullptr), size_(0), capacity_(0) {}

    /**
     * @brief 使用初始化列表构造栈。
     * @param init 初始化元素序列。
     * @return 无。
     * @complexity 均摊 O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    Stack(std::initializer_list<int> init) : Stack() {
        for (int value : init) {
            push(value);
        }
    }

    /**
     * @brief 拷贝构造函数。
     * @param other 被拷贝对象。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    Stack(const Stack& other) : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
        if (capacity_ == 0) {
            return;
        }

        data_ = new int[capacity_];
        for (int i = 0; i < size_; ++i) {
            // 关键步骤：逐元素复制，确保新对象拥有独立存储空间。
            data_[i] = other.data_[i];
        }
    }

    /**
     * @brief 移动构造函数。
     * @param other 即将被移动的对象。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    Stack(Stack&& other) noexcept : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    /**
     * @brief 拷贝赋值运算符。
     * @param other 赋值来源对象。
     * @return 当前对象引用。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    Stack& operator=(const Stack& other) {
        if (this == &other) {
            return *this;
        }
        Stack temp(other);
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
    Stack& operator=(Stack&& other) noexcept {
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

    /**
     * @brief 析构函数。
     * @param 无。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    ~Stack() {
        delete[] data_;
    }

    /**
     * @brief 将元素压入栈顶。
     * @param value 待压入值。
     * @return 无。
     * @complexity 均摊 O(1)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    void push(int value) {
        if (size_ == capacity_) {
            // 边界情况：容量已满时必须先扩容，否则无法写入新元素。
            reserve(capacity_ == 0 ? 4 : capacity_ * 2);
        }

        data_[size_] = value;
        ++size_;
        // 时间复杂度：均摊 O(1)，因为扩容虽然是 O(n)，但不会在每次 push 都发生。
    }

    /**
     * @brief 弹出栈顶元素。
     * @param 无。
     * @return 被弹出的值。
     * @complexity O(1)
     * @throws std::out_of_range 当栈为空时抛出。
     */
    int pop() {
        if (empty()) {
            throw std::out_of_range("空栈无法弹出");
        }

        --size_;
        // 关键步骤：先让 size_ 减一，再读取新的栈顶位置即旧栈顶元素。
        return data_[size_];
    }

    /**
     * @brief 访问栈顶元素（可修改）。
     * @param 无。
     * @return 栈顶元素引用。
     * @complexity O(1)
     * @throws std::out_of_range 当栈为空时抛出。
     */
    int& top() {
        check_not_empty();
        return data_[size_ - 1];
    }

    /**
     * @brief 访问栈顶元素（只读）。
     * @param 无。
     * @return 栈顶元素常量引用。
     * @complexity O(1)
     * @throws std::out_of_range 当栈为空时抛出。
     */
    const int& top() const {
        check_not_empty();
        return data_[size_ - 1];
    }

    /**
     * @brief 清空栈。
     * @param 无。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    void clear() noexcept {
        // 关键步骤：顺序栈只需逻辑清空，已有数组可留待后续复用。
        size_ = 0;
    }

    /**
     * @brief 获取元素个数。
     * @param 无。
     * @return 栈中元素数量。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    int size() const noexcept {
        return size_;
    }

    /**
     * @brief 判断栈是否为空。
     * @param 无。
     * @return 为空返回 true，否则返回 false。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    bool empty() const noexcept {
        return size_ == 0;
    }

    /**
     * @brief 输出栈内容。
     * @param label 输出标签。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因流输出失败抛出 std::ios_base::failure。
     */
    void print(const std::string& label = "栈") const {
        std::cout << label << " [size=" << size_ << ", top->bottom]: ";
        for (int i = size_ - 1; i >= 0; --i) {
            std::cout << data_[i];
            if (i > 0) {
                std::cout << " | ";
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

    /**
     * @brief 扩充底层容量。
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
            new_data[i] = data_[i];
        }

        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }

    /**
     * @brief 检查栈非空。
     * @param 无。
     * @return 无。
     * @complexity O(1)
     * @throws std::out_of_range 当栈为空时抛出。
     */
    void check_not_empty() const {
        if (empty()) {
            throw std::out_of_range("空栈没有栈顶元素");
        }
    }

    /**
     * @brief 交换两个栈对象的内部状态。
     * @param other 另一个栈对象。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    void swap(Stack& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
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
    std::cout << "\n[正常测试] 测试顺序栈的压栈、弹栈、访问栈顶、拷贝与移动\n";
    Stack st{1, 2, 3};
    st.push(4);
    st.push(5);
    st.print("压栈后的栈");
    std::cout << "当前栈顶 = " << st.top() << "\n";
    std::cout << "弹出元素 = " << st.pop() << "\n";
    st.print("弹栈后的栈");

    Stack copied = st;
    copied.top() = 99;
    copied.print("修改副本后的栈");
    st.print("原栈应保持不变");

    Stack moved = std::move(copied);
    moved.print("移动构造后的栈");
}

/**
 * @brief 运行边界测试。
 * @param 无。
 * @return 无。
 * @complexity O(n)
 * @throws 传播内部可能出现的异常。
 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 测试空栈、单元素栈与 clear 操作\n";
    Stack st;
    std::cout << "空栈是否为空：" << (st.empty() ? "是" : "否") << "\n";
    st.push(10);
    st.print("单元素栈");
    std::cout << "弹出唯一元素 = " << st.pop() << "\n";
    std::cout << "删除后是否为空：" << (st.empty() ? "是" : "否") << "\n";

    st.push(1);
    st.push(2);
    st.push(3);
    st.print("重新压入后的栈");
    st.clear();
    st.print("clear 之后的栈");
}

/**
 * @brief 运行异常测试。
 * @param 无。
 * @return 无。
 * @complexity O(1)
 * @throws 不主动抛出，内部异常均被捕获处理。
 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 测试空栈 pop 和 top\n";
    try {
        Stack st;
        st.pop();
    } catch (const std::exception& e) {
        std::cout << "捕获到弹栈异常：" << e.what() << "\n";
    }

    try {
        Stack st;
        std::cout << st.top() << "\n";
    } catch (const std::exception& e) {
        std::cout << "捕获到取栈顶异常：" << e.what() << "\n";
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
    std::cout << "===== 栈参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== 栈参考实现测试结束 =====\n";
    return 0;
}