#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

/**
 * @file linked_list_double_solution.cpp
 * @brief 双向链表完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | DoubleLinkedList() | O(1) | 初始化空链表 |
 * | DoubleLinkedList(init) | O(n) | 逐个尾插 |
 * | 拷贝构造 | O(n) | 深拷贝全部结点 |
 * | 移动构造 | O(1) | 接管头尾指针 |
 * | 拷贝赋值 | O(n) | 复制并交换 |
 * | 移动赋值 | O(1) | 释放旧资源并接管 |
 * | 析构 / clear | O(n) | 逐结点释放 |
 * | push_front / push_back | O(1) | 直接维护头尾指针 |
 * | pop_front / pop_back | O(1) | 直接删除头尾结点 |
 * | insert_at / remove_at / at | O(n) | 需要定位目标位置 |
 * | find / print | O(n) | 线性遍历 |
 */
class DoubleLinkedList {
private:
    struct Node {
        int value;
        Node* prev;
        Node* next;

        /**
         * @brief 构造双向链表结点。
         * @param v 结点值。
         * @param p 前驱指针。
         * @param n 后继指针。
         * @return 无。
         * @complexity O(1)
         * @throws 不抛出异常。
         */
        Node(int v, Node* p = nullptr, Node* n = nullptr) : value(v), prev(p), next(n) {}
    };

public:
    /**
     * @brief 默认构造空双向链表。
     * @param 无。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    DoubleLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

    /**
     * @brief 使用初始化列表构造双向链表。
     * @param init 初始化元素序列。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    DoubleLinkedList(std::initializer_list<int> init) : DoubleLinkedList() {
        for (int value : init) {
            push_back(value);
        }
    }

    /**
     * @brief 拷贝构造函数。
     * @param other 被拷贝链表。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    DoubleLinkedList(const DoubleLinkedList& other) : DoubleLinkedList() {
        Node* current = other.head_;
        while (current != nullptr) {
            push_back(current->value);
            current = current->next;
        }
    }

    /**
     * @brief 移动构造函数。
     * @param other 即将被移动的链表。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    DoubleLinkedList(DoubleLinkedList&& other) noexcept
        : head_(other.head_), tail_(other.tail_), size_(other.size_) {
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }

    /**
     * @brief 拷贝赋值运算符。
     * @param other 赋值来源链表。
     * @return 当前对象引用。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    DoubleLinkedList& operator=(const DoubleLinkedList& other) {
        if (this == &other) {
            return *this;
        }
        DoubleLinkedList temp(other);
        swap(temp);
        return *this;
    }

    /**
     * @brief 移动赋值运算符。
     * @param other 赋值来源链表。
     * @return 当前对象引用。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    DoubleLinkedList& operator=(DoubleLinkedList&& other) noexcept {
        if (this == &other) {
            return *this;
        }

        clear();
        head_ = other.head_;
        tail_ = other.tail_;
        size_ = other.size_;

        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
        return *this;
    }

    /**
     * @brief 析构函数。
     * @param 无。
     * @return 无。
     * @complexity O(n)
     * @throws 不抛出异常。
     */
    ~DoubleLinkedList() {
        clear();
    }

    /**
     * @brief 在头部插入元素。
     * @param value 待插入值。
     * @return 无。
     * @complexity O(1)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    void push_front(int value) {
        Node* node = new Node(value, nullptr, head_);
        if (head_ != nullptr) {
            head_->prev = node;
        }
        head_ = node;

        // 边界情况：空链表时头尾都应指向新结点。
        if (tail_ == nullptr) {
            tail_ = node;
        }
        ++size_;
    }

    /**
     * @brief 在尾部插入元素。
     * @param value 待插入值。
     * @return 无。
     * @complexity O(1)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    void push_back(int value) {
        Node* node = new Node(value, tail_, nullptr);
        if (tail_ != nullptr) {
            tail_->next = node;
        }
        tail_ = node;

        // 边界情况：空链表尾插时同时更新 head_。
        if (head_ == nullptr) {
            head_ = node;
        }
        ++size_;
    }

    /**
     * @brief 删除头结点。
     * @param 无。
     * @return 被删除的值。
     * @complexity O(1)
     * @throws std::out_of_range 当链表为空时抛出。
     */
    int pop_front() {
        if (empty()) {
            throw std::out_of_range("空链表无法头删");
        }

        Node* target = head_;
        const int removed = target->value;
        head_ = head_->next;

        if (head_ != nullptr) {
            head_->prev = nullptr;
        } else {
            // 边界情况：删除唯一结点后，tail_ 也必须置空。
            tail_ = nullptr;
        }

        delete target;
        --size_;
        return removed;
    }

    /**
     * @brief 删除尾结点。
     * @param 无。
     * @return 被删除的值。
     * @complexity O(1)
     * @throws std::out_of_range 当链表为空时抛出。
     */
    int pop_back() {
        if (empty()) {
            throw std::out_of_range("空链表无法尾删");
        }

        Node* target = tail_;
        const int removed = target->value;
        tail_ = tail_->prev;

        if (tail_ != nullptr) {
            tail_->next = nullptr;
        } else {
            // 边界情况：删除唯一结点后，head_ 也必须置空。
            head_ = nullptr;
        }

        delete target;
        --size_;
        return removed;
    }

    /**
     * @brief 在指定位置插入元素。
     * @param index 插入下标，允许等于 size()。
     * @param value 待插入值。
     * @return 无。
     * @complexity O(n)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    void insert_at(int index, int value) {
        if (index < 0 || index > size_) {
            throw std::out_of_range("插入位置越界");
        }

        if (index == 0) {
            push_front(value);
            return;
        }
        if (index == size_) {
            push_back(value);
            return;
        }

        Node* current = node_at(index);
        Node* prev = current->prev;
        Node* node = new Node(value, prev, current);

        // 关键步骤：同时维护前驱和后继两个方向的指针。
        prev->next = node;
        current->prev = node;
        ++size_;
    }

    /**
     * @brief 删除指定位置元素。
     * @param index 删除下标。
     * @return 被删除的值。
     * @complexity O(n)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    int remove_at(int index) {
        check_index(index);
        if (index == 0) {
            return pop_front();
        }
        if (index == size_ - 1) {
            return pop_back();
        }

        Node* target = node_at(index);
        Node* prev = target->prev;
        Node* next = target->next;

        prev->next = next;
        next->prev = prev;

        const int removed = target->value;
        delete target;
        --size_;
        return removed;
    }

    /**
     * @brief 访问指定位置元素（可修改）。
     * @param index 元素下标。
     * @return 对应值的引用。
     * @complexity O(n)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    int& at(int index) {
        return node_at(index)->value;
    }

    /**
     * @brief 访问指定位置元素（只读）。
     * @param index 元素下标。
     * @return 对应值的常量引用。
     * @complexity O(n)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    const int& at(int index) const {
        return node_at(index)->value;
    }

    /**
     * @brief 查找目标值第一次出现的位置。
     * @param value 待查找值。
     * @return 找到返回下标，否则返回 -1。
     * @complexity O(n)
     * @throws 不抛出异常。
     */
    int find(int value) const noexcept {
        Node* current = head_;
        int index = 0;
        while (current != nullptr) {
            if (current->value == value) {
                return index;
            }
            current = current->next;
            ++index;
        }
        return -1;
    }

    /**
     * @brief 清空链表。
     * @param 无。
     * @return 无。
     * @complexity O(n)
     * @throws 不抛出异常。
     */
    void clear() noexcept {
        Node* current = head_;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head_ = nullptr;
        tail_ = nullptr;
        size_ = 0;
    }

    /**
     * @brief 获取链表长度。
     * @param 无。
     * @return 元素个数。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    int size() const noexcept {
        return size_;
    }

    /**
     * @brief 判断链表是否为空。
     * @param 无。
     * @return 为空返回 true，否则返回 false。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    bool empty() const noexcept {
        return size_ == 0;
    }

    /**
     * @brief 输出链表内容。
     * @param label 输出标签。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因流输出失败抛出 std::ios_base::failure。
     */
    void print(const std::string& label = "双向链表") const {
        std::cout << label << " [size=" << size_ << "]: ";
        Node* current = head_;
        while (current != nullptr) {
            std::cout << current->value;
            if (current->next != nullptr) {
                std::cout << " <-> ";
            }
            current = current->next;
        }
        std::cout << "\n";
    }

private:
    Node* head_;
    Node* tail_;
    int size_;

    /**
     * @brief 返回指定位置结点（可修改）。
     * @param index 结点下标。
     * @return 对应结点指针。
     * @complexity O(n)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    Node* node_at(int index) {
        check_index(index);

        // 关键步骤：利用双向链表特性，从更近的一端开始遍历以减少步数。
        if (index < size_ / 2) {
            Node* current = head_;
            for (int i = 0; i < index; ++i) {
                current = current->next;
            }
            return current;
        }

        Node* current = tail_;
        for (int i = size_ - 1; i > index; --i) {
            current = current->prev;
        }
        return current;
    }

    /**
     * @brief 返回指定位置结点（只读）。
     * @param index 结点下标。
     * @return 对应结点常量指针。
     * @complexity O(n)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    const Node* node_at(int index) const {
        check_index(index);
        if (index < size_ / 2) {
            Node* current = head_;
            for (int i = 0; i < index; ++i) {
                current = current->next;
            }
            return current;
        }
        Node* current = tail_;
        for (int i = size_ - 1; i > index; --i) {
            current = current->prev;
        }
        return current;
    }

    /**
     * @brief 检查下标是否合法。
     * @param index 待检查下标。
     * @return 无。
     * @complexity O(1)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    void check_index(int index) const {
        if (index < 0 || index >= size_) {
            throw std::out_of_range("链表下标越界");
        }
    }

    /**
     * @brief 交换两个链表内部状态。
     * @param other 另一个链表对象。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    void swap(DoubleLinkedList& other) noexcept {
        std::swap(head_, other.head_);
        std::swap(tail_, other.tail_);
        std::swap(size_, other.size_);
    }
};

/**
 * @brief 运行双向链表正常测试。
 * @param 无。
 * @return 无。
 * @complexity O(n)
 * @throws 传播内部可能出现的异常。
 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 测试双向链表的首尾插删、中间插删、拷贝与移动\n";
    DoubleLinkedList list{1, 2, 3};
    list.push_front(0);
    list.push_back(4);
    list.insert_at(2, 99);
    list.print("插入后的双向链表");
    std::cout << "删除下标 2 的元素，删除值 = " << list.remove_at(2) << "\n";
    list.print("删除后的双向链表");
    std::cout << "头删得到 = " << list.pop_front() << "\n";
    std::cout << "尾删得到 = " << list.pop_back() << "\n";
    list.print("头尾删除后的双向链表");

    DoubleLinkedList copied = list;
    copied.at(0) = 500;
    copied.print("修改副本后的双向链表");
    list.print("原双向链表应保持不变");

    DoubleLinkedList moved = std::move(copied);
    moved.print("移动构造后的双向链表");
}

/**
 * @brief 运行双向链表边界测试。
 * @param 无。
 * @return 无。
 * @complexity O(n)
 * @throws 传播内部可能出现的异常。
 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 测试空链表、单元素链表和首尾边界插入删除\n";
    DoubleLinkedList list;
    std::cout << "空链表是否为空：" << (list.empty() ? "是" : "否") << "\n";
    list.push_back(10);
    list.print("单元素双向链表");
    std::cout << "删除唯一元素 = " << list.pop_back() << "\n";
    std::cout << "删除后是否为空：" << (list.empty() ? "是" : "否") << "\n";

    list.push_front(1);
    list.insert_at(1, 2);
    list.insert_at(2, 3);
    list.print("重新插入后的双向链表");
}

/**
 * @brief 运行双向链表异常测试。
 * @param 无。
 * @return 无。
 * @complexity O(1)
 * @throws 不主动抛出，内部异常均被捕获处理。
 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 测试空链表删除和非法访问\n";
    try {
        DoubleLinkedList list;
        list.pop_front();
    } catch (const std::exception& e) {
        std::cout << "捕获到头删异常：" << e.what() << "\n";
    }

    try {
        DoubleLinkedList list{1, 2, 3};
        std::cout << list.at(10) << "\n";
    } catch (const std::exception& e) {
        std::cout << "捕获到访问异常：" << e.what() << "\n";
    }

    try {
        DoubleLinkedList list{1, 2, 3};
        list.insert_at(-1, 100);
    } catch (const std::exception& e) {
        std::cout << "捕获到插入异常：" << e.what() << "\n";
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
    std::cout << "===== 双向链表参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== 双向链表参考实现测试结束 =====\n";
    return 0;
}