#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

/**
 * @file linked_list_single_solution.cpp
 * @brief 单链表完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | SingleLinkedList() | O(1) | 初始化空链表 |
 * | SingleLinkedList(init) | O(n) | 逐个尾插 |
 * | 拷贝构造 | O(n) | 深拷贝全部结点 |
 * | 移动构造 | O(1) | 接管头尾指针 |
 * | 拷贝赋值 | O(n) | 复制并交换 |
 * | 移动赋值 | O(1) | 释放后接管资源 |
 * | 析构 / clear | O(n) | 逐结点释放 |
 * | push_front | O(1) | 头部插入 |
 * | push_back | O(1) | 维护 tail 指针后可 O(1) 尾插 |
 * | insert_at | O(n) | 需要定位前驱结点 |
 * | remove_at | O(n) | 需要定位前驱结点 |
 * | at / find / print | O(n) | 线性访问 |
 */
class SingleLinkedList {
private:
    struct Node {
        int value;
        Node* next;

        /**
         * @brief 构造单链表结点。
         * @param v 结点存储的值。
         * @param n 后继指针。
         * @return 无。
         * @complexity O(1)
         * @throws 不抛出异常。
         */
        Node(int v, Node* n = nullptr) : value(v), next(n) {}
    };

public:
    /**
     * @brief 默认构造空单链表。
     * @param 无。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    SingleLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

    /**
     * @brief 使用初始化列表构造单链表。
     * @param init 初始化元素序列。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    SingleLinkedList(std::initializer_list<int> init) : SingleLinkedList() {
        // 关键步骤：按顺序尾插，保持初始化列表的原有顺序。
        for (int value : init) {
            push_back(value);
        }
    }

    /**
     * @brief 拷贝构造函数，执行深拷贝。
     * @param other 被拷贝链表。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    SingleLinkedList(const SingleLinkedList& other) : SingleLinkedList() {
        // 关键步骤：从头到尾遍历源链表，并逐个尾插新结点。
        Node* current = other.head_;
        while (current != nullptr) {
            push_back(current->value);
            current = current->next;
        }
    }

    /**
     * @brief 移动构造函数，接管源链表资源。
     * @param other 即将被移动的链表。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    SingleLinkedList(SingleLinkedList&& other) noexcept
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
    SingleLinkedList& operator=(const SingleLinkedList& other) {
        if (this == &other) {
            // 边界情况：自赋值时无需处理。
            return *this;
        }
        SingleLinkedList temp(other);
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
    SingleLinkedList& operator=(SingleLinkedList&& other) noexcept {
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
     * @brief 析构函数，释放所有结点。
     * @param 无。
     * @return 无。
     * @complexity O(n)
     * @throws 不抛出异常。
     */
    ~SingleLinkedList() {
        clear();
    }

    /**
     * @brief 在头部插入元素。
     * @param value 待插入的值。
     * @return 无。
     * @complexity O(1)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    void push_front(int value) {
        // 关键步骤：新结点 next 指向旧头结点，再更新 head_。
        Node* node = new Node(value, head_);
        head_ = node;

        // 边界情况：若原链表为空，则头尾应同时指向新结点。
        if (tail_ == nullptr) {
            tail_ = node;
        }

        ++size_;
    }

    /**
     * @brief 在尾部插入元素。
     * @param value 待插入的值。
     * @return 无。
     * @complexity O(1)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    void push_back(int value) {
        Node* node = new Node(value);

        // 边界情况：空链表尾插等价于初始化头尾指针。
        if (tail_ == nullptr) {
            head_ = tail_ = node;
        } else {
            // 关键步骤：旧尾结点 next 指向新结点，再更新 tail_。
            tail_->next = node;
            tail_ = node;
        }

        ++size_;
    }

    /**
     * @brief 在指定位置插入元素。
     * @param index 插入位置，允许等于 size()。
     * @param value 待插入的值。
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

        Node* prev = node_at(index - 1);
        // 关键步骤：把新结点插入 prev 和原后继之间。
        prev->next = new Node(value, prev->next);
        ++size_;
        // 时间复杂度：O(n) 因为核心成本是定位第 index-1 个结点。
    }

    /**
     * @brief 删除指定位置元素。
     * @param index 待删除元素下标。
     * @return 被删除的值。
     * @complexity O(n)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    int remove_at(int index) {
        check_index(index);

        Node* target = nullptr;
        if (index == 0) {
            target = head_;
            head_ = head_->next;
            // 边界情况：删除唯一结点后，tail_ 也必须置空。
            if (head_ == nullptr) {
                tail_ = nullptr;
            }
        } else {
            Node* prev = node_at(index - 1);
            target = prev->next;
            prev->next = target->next;
            if (target == tail_) {
                tail_ = prev;
            }
        }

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
     * @brief 清空链表并释放全部结点。
     * @param 无。
     * @return 无。
     * @complexity O(n)
     * @throws 不抛出异常。
     */
    void clear() noexcept {
        Node* current = head_;
        while (current != nullptr) {
            // 关键步骤：先保存下一个结点，再释放当前结点。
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
    void print(const std::string& label = "单链表") const {
        std::cout << label << " [size=" << size_ << "]: ";
        Node* current = head_;
        while (current != nullptr) {
            std::cout << current->value;
            if (current->next != nullptr) {
                std::cout << " -> ";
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
     * @brief 返回指定位置的结点指针（可修改）。
     * @param index 结点下标。
     * @return 对应结点指针。
     * @complexity O(n)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    Node* node_at(int index) {
        check_index(index);
        Node* current = head_;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }
        return current;
    }

    /**
     * @brief 返回指定位置的结点指针（只读）。
     * @param index 结点下标。
     * @return 对应结点常量指针。
     * @complexity O(n)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    const Node* node_at(int index) const {
        check_index(index);
        Node* current = head_;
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
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    void check_index(int index) const {
        if (index < 0 || index >= size_) {
            throw std::out_of_range("链表下标越界");
        }
    }

    /**
     * @brief 交换两个链表的内部状态。
     * @param other 另一个链表对象。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    void swap(SingleLinkedList& other) noexcept {
        std::swap(head_, other.head_);
        std::swap(tail_, other.tail_);
        std::swap(size_, other.size_);
    }
};

/**
 * @brief 运行单链表正常测试。
 * @param 无。
 * @return 无。
 * @complexity O(n)
 * @throws 传播内部可能出现的异常。
 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 测试单链表的头插、尾插、插入、删除、拷贝和移动\n";
    SingleLinkedList list{1, 2, 3};
    list.push_front(0);
    list.push_back(4);
    list.insert_at(2, 99);
    list.print("插入后的单链表");
    std::cout << "删除下标 3 的元素，删除值 = " << list.remove_at(3) << "\n";
    list.print("删除后的单链表");
    std::cout << "查找 99 的位置 = " << list.find(99) << "\n";

    SingleLinkedList copied = list;
    copied.at(0) = 500;
    copied.print("修改副本后的单链表");
    list.print("原单链表应保持不变");

    SingleLinkedList moved = std::move(copied);
    moved.print("移动构造后的单链表");
}

/**
 * @brief 运行单链表边界测试。
 * @param 无。
 * @return 无。
 * @complexity O(n)
 * @throws 传播内部可能出现的异常。
 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 测试空链表、单元素链表和首尾位置操作\n";
    SingleLinkedList list;
    std::cout << "空链表是否为空：" << (list.empty() ? "是" : "否") << "\n";
    list.push_back(10);
    list.print("单元素链表");
    std::cout << "删除唯一元素 = " << list.remove_at(0) << "\n";
    std::cout << "删除后是否为空：" << (list.empty() ? "是" : "否") << "\n";

    list.push_front(7);
    list.push_back(8);
    list.insert_at(1, 100);
    list.print("重新插入后的链表");
}

/**
 * @brief 运行单链表异常测试。
 * @param 无。
 * @return 无。
 * @complexity O(1)
 * @throws 不主动抛出，内部异常均被捕获处理。
 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 测试非法访问和非法删除\n";
    try {
        SingleLinkedList list;
        list.remove_at(0);
    } catch (const std::exception& e) {
        std::cout << "捕获到删除异常：" << e.what() << "\n";
    }

    try {
        SingleLinkedList list{1, 2, 3};
        std::cout << list.at(10) << "\n";
    } catch (const std::exception& e) {
        std::cout << "捕获到访问异常：" << e.what() << "\n";
    }

    try {
        SingleLinkedList list{1, 2, 3};
        list.insert_at(5, 100);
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
    std::cout << "===== 单链表参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== 单链表参考实现测试结束 =====\n";
    return 0;
}