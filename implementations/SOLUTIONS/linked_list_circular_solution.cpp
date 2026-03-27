#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

/**
 * @file linked_list_circular_solution.cpp
 * @brief 循环单链表完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | CircularLinkedList() | O(1) | 初始化空循环链表 |
 * | CircularLinkedList(init) | O(n) | 逐个尾插建立循环结构 |
 * | 拷贝构造 | O(n) | 深拷贝全部结点 |
 * | 移动构造 | O(1) | 接管 tail_ 与 size_ |
 * | 拷贝赋值 | O(n) | copy-and-swap |
 * | 移动赋值 | O(1) | 释放旧资源后接管 |
 * | 析构 / clear | O(n) | 逐结点释放 |
 * | push_front / push_back | O(1) | 只维护 tail_ 与 tail_->next |
 * | pop_front | O(1) | 删除头结点 |
 * | pop_back | O(n) | 需找到尾前驱 |
 * | insert_at / remove_at / at | O(n) | 需要定位位置 |
 * | find / print | O(n) | 顺环遍历一圈 |
 */
class CircularLinkedList {
private:
    struct Node {
        int value;
        Node* next;

        /**
         * @brief 构造循环链表结点。
         * @param v 结点值。
         * @param n 后继结点指针。
         * @return 无。
         * @complexity O(1)
         * @throws 不抛出异常。
         */
        Node(int v, Node* n = nullptr) : value(v), next(n) {}
    };

public:
    /**
     * @brief 默认构造空循环链表。
     * @param 无。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    CircularLinkedList() : tail_(nullptr), size_(0) {}

    /**
     * @brief 使用初始化列表构造循环链表。
     * @param init 初始化元素序列。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    CircularLinkedList(std::initializer_list<int> init) : CircularLinkedList() {
        for (int value : init) {
            push_back(value);
        }
    }

    /**
     * @brief 拷贝构造函数。
     * @param other 被拷贝对象。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    CircularLinkedList(const CircularLinkedList& other) : CircularLinkedList() {
        if (other.empty()) {
            return;
        }

        Node* current = other.tail_->next;
        for (int i = 0; i < other.size_; ++i) {
            // 关键步骤：顺着原循环链表走一圈，逐个尾插实现深拷贝。
            push_back(current->value);
            current = current->next;
        }
    }

    /**
     * @brief 移动构造函数。
     * @param other 即将被移动的对象。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    CircularLinkedList(CircularLinkedList&& other) noexcept : tail_(other.tail_), size_(other.size_) {
        other.tail_ = nullptr;
        other.size_ = 0;
    }

    /**
     * @brief 拷贝赋值运算符。
     * @param other 赋值来源对象。
     * @return 当前对象引用。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    CircularLinkedList& operator=(const CircularLinkedList& other) {
        if (this == &other) {
            return *this;
        }

        CircularLinkedList temp(other);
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
    CircularLinkedList& operator=(CircularLinkedList&& other) noexcept {
        if (this == &other) {
            return *this;
        }

        // 关键步骤：先释放当前资源，再直接接管对方资源。
        clear();
        tail_ = other.tail_;
        size_ = other.size_;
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
    ~CircularLinkedList() {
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
        if (empty()) {
            Node* node = new Node(value);
            // 边界情况：空链表时，新结点应指向自己形成闭环。
            node->next = node;
            tail_ = node;
            size_ = 1;
            return;
        }

        Node* head = tail_->next;
        Node* node = new Node(value, head);
        // 关键步骤：tail_->next 始终表示头结点，因此头插只需改这里。
        tail_->next = node;
        ++size_;
        // 时间复杂度：O(1)，因为无需遍历，只改常数个指针。
    }

    /**
     * @brief 在尾部插入元素。
     * @param value 待插入值。
     * @return 无。
     * @complexity O(1)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    void push_back(int value) {
        push_front(value);
        // 关键步骤：先按头插把结点接入环，再把 tail_ 后移到新结点即可视为尾插。
        tail_ = tail_->next;
        // 时间复杂度：O(1)，因为 push_front 和移动 tail_ 都是常数操作。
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
            throw std::out_of_range("空循环链表无法头删");
        }

        Node* head = tail_->next;
        const int removed = head->value;

        if (size_ == 1) {
            // 边界情况：删除唯一结点后，tail_ 必须置空。
            delete head;
            tail_ = nullptr;
            size_ = 0;
            return removed;
        }

        // 关键步骤：让尾结点直接指向旧头的后继，即可完成头删。
        tail_->next = head->next;
        delete head;
        --size_;
        // 时间复杂度：O(1)，因为不需要查找前驱。
        return removed;
    }

    /**
     * @brief 删除尾结点。
     * @param 无。
     * @return 被删除的值。
     * @complexity O(n)
     * @throws std::out_of_range 当链表为空时抛出。
     */
    int pop_back() {
        if (empty()) {
            throw std::out_of_range("空循环链表无法尾删");
        }

        if (size_ == 1) {
            return pop_front();
        }

        Node* prev = tail_->next;
        // 关键步骤：循环单链表删除尾结点时，必须先找到尾结点的前驱。
        while (prev->next != tail_) {
            prev = prev->next;
        }

        const int removed = tail_->value;
        prev->next = tail_->next;
        delete tail_;
        tail_ = prev;
        --size_;
        // 时间复杂度：O(n)，因为需要从头走到尾前驱。
        return removed;
    }

    /**
     * @brief 在指定位置插入元素。
     * @param index 插入位置，允许等于 size()。
     * @param value 待插入值。
     * @return 无。
     * @complexity O(n)
     * @throws std::out_of_range 当下标非法时抛出。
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

        Node* prev = tail_->next;
        for (int i = 0; i < index - 1; ++i) {
            prev = prev->next;
        }

        Node* node = new Node(value, prev->next);
        prev->next = node;
        ++size_;
        // 时间复杂度：O(n)，因为需要遍历到插入位置的前驱。
    }

    /**
     * @brief 删除指定位置结点。
     * @param index 删除下标。
     * @return 被删除的值。
     * @complexity O(n)
     * @throws std::out_of_range 当下标非法时抛出。
     */
    int remove_at(int index) {
        check_index(index);

        if (index == 0) {
            return pop_front();
        }
        if (index == size_ - 1) {
            return pop_back();
        }

        Node* prev = tail_->next;
        for (int i = 0; i < index - 1; ++i) {
            prev = prev->next;
        }

        Node* target = prev->next;
        const int removed = target->value;
        prev->next = target->next;
        delete target;
        --size_;
        // 时间复杂度：O(n)，因为需要先定位前驱结点。
        return removed;
    }

    /**
     * @brief 访问指定位置元素（可修改）。
     * @param index 元素下标。
     * @return 对应值的引用。
     * @complexity O(n)
     * @throws std::out_of_range 当下标非法时抛出。
     */
    int& at(int index) {
        return node_at(index)->value;
    }

    /**
     * @brief 访问指定位置元素（只读）。
     * @param index 元素下标。
     * @return 对应值的常量引用。
     * @complexity O(n)
     * @throws std::out_of_range 当下标非法时抛出。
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
        if (empty()) {
            return -1;
        }

        Node* current = tail_->next;
        for (int index = 0; index < size_; ++index) {
            if (current->value == value) {
                return index;
            }
            current = current->next;
        }
        return -1;
    }

    /**
     * @brief 清空循环链表。
     * @param 无。
     * @return 无。
     * @complexity O(n)
     * @throws 不抛出异常。
     */
    void clear() noexcept {
        if (empty()) {
            return;
        }

        Node* current = tail_->next;
        tail_->next = nullptr;
        // 关键步骤：先打破环，再按普通单链表方式释放，避免无限循环。
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        tail_ = nullptr;
        size_ = 0;
        // 时间复杂度：O(n)，因为每个结点恰好释放一次。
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
     * @brief 输出循环链表内容。
     * @param label 输出标签。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因流输出失败抛出 std::ios_base::failure。
     */
    void print(const std::string& label = "循环链表") const {
        std::cout << label << " [size=" << size_ << "]: ";
        if (empty()) {
            std::cout << "(empty)\n";
            return;
        }

        Node* current = tail_->next;
        for (int i = 0; i < size_; ++i) {
            std::cout << current->value;
            if (i + 1 < size_) {
                std::cout << " -> ";
            }
            current = current->next;
        }
        std::cout << " -> (回到头结点)\n";
    }

private:
    Node* tail_;
    int size_;

    /**
     * @brief 返回指定位置结点（可修改）。
     * @param index 结点下标。
     * @return 对应结点指针。
     * @complexity O(n)
     * @throws std::out_of_range 当下标非法时抛出。
     */
    Node* node_at(int index) {
        check_index(index);
        Node* current = tail_->next;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }
        return current;
    }

    /**
     * @brief 返回指定位置结点（只读）。
     * @param index 结点下标。
     * @return 对应结点常量指针。
     * @complexity O(n)
     * @throws std::out_of_range 当下标非法时抛出。
     */
    const Node* node_at(int index) const {
        check_index(index);
        Node* current = tail_->next;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }
        return current;
    }

    /**
     * @brief 检查下标是否合法。
     * @param index 待检查下标。
     * @return 无。
     * @complexity O(1)
     * @throws std::out_of_range 当下标非法时抛出。
     */
    void check_index(int index) const {
        if (index < 0 || index >= size_) {
            throw std::out_of_range("循环链表下标越界");
        }
    }

    /**
     * @brief 交换两个链表内部状态。
     * @param other 另一个对象。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    void swap(CircularLinkedList& other) noexcept {
        std::swap(tail_, other.tail_);
        std::swap(size_, other.size_);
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
    std::cout << "\n[正常测试] 测试循环链表的头尾插删、中间插删、拷贝与移动\n";
    CircularLinkedList list{1, 2, 3};
    list.push_front(0);
    list.push_back(4);
    list.insert_at(2, 99);
    list.print("插入后的循环链表");
    std::cout << "删除下标 2 的元素，删除值 = " << list.remove_at(2) << "\n";
    std::cout << "尾删得到 = " << list.pop_back() << "\n";
    list.print("删除后的循环链表");

    CircularLinkedList copied = list;
    copied.at(0) = 500;
    copied.print("修改副本后的循环链表");
    list.print("原循环链表应保持不变");

    CircularLinkedList moved = std::move(copied);
    moved.print("移动构造后的循环链表");
}

/**
 * @brief 运行边界测试。
 * @param 无。
 * @return 无。
 * @complexity O(n)
 * @throws 传播内部可能出现的异常。
 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 测试空链表、单元素链表以及首尾边界操作\n";
    CircularLinkedList list;
    std::cout << "空链表是否为空：" << (list.empty() ? "是" : "否") << "\n";
    list.push_back(10);
    list.print("单元素循环链表");
    std::cout << "删除唯一元素 = " << list.pop_front() << "\n";
    std::cout << "删除后是否为空：" << (list.empty() ? "是" : "否") << "\n";

    list.push_front(1);
    list.insert_at(1, 2);
    list.insert_at(2, 3);
    list.print("重新插入后的循环链表");
}

/**
 * @brief 运行异常测试。
 * @param 无。
 * @return 无。
 * @complexity O(1)
 * @throws 不主动抛出，内部异常均被捕获处理。
 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 测试空链表删除与非法访问\n";
    try {
        CircularLinkedList list;
        list.pop_front();
    } catch (const std::exception& e) {
        std::cout << "捕获到头删异常：" << e.what() << "\n";
    }

    try {
        CircularLinkedList list{1, 2, 3};
        std::cout << list.at(5) << "\n";
    } catch (const std::exception& e) {
        std::cout << "捕获到访问异常：" << e.what() << "\n";
    }

    try {
        CircularLinkedList list{1, 2, 3};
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
    std::cout << "===== 循环链表参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== 循环链表参考实现测试结束 =====\n";
    return 0;
}