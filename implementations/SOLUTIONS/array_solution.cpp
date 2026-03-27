#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

/**
 * @file array_solution.cpp
 * @brief 动态数组完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | DynamicArray() | O(1) | 初始化基础成员 |
 * | DynamicArray(capacity) | O(n) | 分配并初始化容量位置 |
 * | DynamicArray(init) | O(n) | 拷贝初始化列表元素 |
 * | 拷贝构造 | O(n) | 深拷贝全部元素 |
 * | 移动构造 | O(1) | 转移指针与元数据 |
 * | 拷贝赋值 | O(n) | 复制并交换 |
 * | 移动赋值 | O(1) | 释放旧资源后接管新资源 |
 * | ~DynamicArray() | O(1) | 释放数组内存 |
 * | push_back | 均摊 O(1) | 扩容时为 O(n) |
 * | insert | O(n) | 需要搬移尾部元素 |
 * | remove_at | O(n) | 需要左移后续元素 |
 * | at / operator[] | O(1) | 直接按下标访问 |
 * | find | O(n) | 线性扫描 |
 * | clear | O(1) | 仅重置逻辑长度 |
 * | print | O(n) | 遍历输出 |
 */
class DynamicArray {
public:
    /**
     * @brief 默认构造一个空动态数组。
     * @param 无。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    DynamicArray() : DynamicArray(4) {}

    /**
     * @brief 按指定容量构造动态数组。
     * @param capacity 初始容量，必须大于 0。
     * @return 无。
     * @complexity O(n)
     * @throws std::invalid_argument 当 capacity <= 0 时抛出。
     */
    explicit DynamicArray(int capacity)
        : data_(nullptr), size_(0), capacity_(capacity) {
        if (capacity <= 0) {
            throw std::invalid_argument("初始容量必须为正数");
        }

        // 关键步骤：为底层数组分配连续内存空间。
        data_ = new int[capacity_]{};
        // 时间复杂度：O(n) 因为值初始化会处理 capacity_ 个位置。
    }

    /**
     * @brief 使用初始化列表构造动态数组。
     * @param init 初始化元素序列。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    DynamicArray(std::initializer_list<int> init)
        : data_(new int[init.size() == 0 ? 4 : static_cast<int>(init.size())]),
          size_(0),
          capacity_(init.size() == 0 ? 4 : static_cast<int>(init.size())) {
        // 关键步骤：顺序遍历初始化列表，逐个拷贝到数组中。
        for (int value : init) {
            data_[size_++] = value;
        }
        // 时间复杂度：O(n) 因为需要写入全部初始化元素。
    }

    /**
     * @brief 拷贝构造函数，执行深拷贝。
     * @param other 被拷贝的动态数组。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    DynamicArray(const DynamicArray& other)
        : data_(new int[other.capacity_]), size_(other.size_), capacity_(other.capacity_) {
        // 关键步骤：逐个复制元素，确保两个对象拥有独立内存。
        for (int i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
        // 时间复杂度：O(n) 因为复制了 size_ 个元素。
    }

    /**
     * @brief 移动构造函数，接管资源所有权。
     * @param other 即将被移动的动态数组。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    DynamicArray(DynamicArray&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        // 关键步骤：把源对象指针直接转移过来，避免深拷贝成本。
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    /**
     * @brief 拷贝赋值运算符，使用复制并交换保证异常安全。
     * @param other 赋值来源对象。
     * @return 当前对象引用。
     * @complexity O(n)
     * @throws 可能因内存分配失败抛出 std::bad_alloc。
     */
    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) {
            // 边界情况：自赋值时直接返回，避免重复工作。
            return *this;
        }

        // 关键步骤：先构造临时副本，成功后再交换，确保强异常安全。
        DynamicArray temp(other);
        swap(temp);
        // 时间复杂度：O(n) 因为核心成本在拷贝构造临时对象。
        return *this;
    }

    /**
     * @brief 移动赋值运算符，释放旧资源并接管新资源。
     * @param other 赋值来源对象。
     * @return 当前对象引用。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this == &other) {
            // 边界情况：自移动赋值虽少见，但仍安全返回。
            return *this;
        }

        // 关键步骤：先释放当前对象已有资源，防止内存泄漏。
        delete[] data_;

        // 关键步骤：直接接管对方资源，避免逐元素拷贝。
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;

        // 关键步骤：把源对象置为空状态，避免析构时重复释放。
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
        return *this;
    }

    /**
     * @brief 析构函数，释放动态数组资源。
     * @param 无。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    ~DynamicArray() {
        delete[] data_;
    }

    /**
     * @brief 在数组尾部追加一个元素。
     * @param value 待插入的值。
     * @return 无。
     * @complexity 均摊 O(1)
     * @throws 可能因扩容分配失败抛出 std::bad_alloc。
     */
    void push_back(int value) {
        // 边界情况：当数组已满时，必须先扩容再写入。
        if (size_ == capacity_) {
            resize(capacity_ == 0 ? 1 : capacity_ * 2);
        }

        // 关键步骤：把新元素放到逻辑尾部，然后更新长度。
        data_[size_] = value;
        ++size_;
        // 时间复杂度：均摊 O(1) 因为扩容不是每次都发生。
    }

    /**
     * @brief 在指定下标插入元素。
     * @param index 插入位置，允许等于当前长度表示尾插。
     * @param value 待插入的值。
     * @return 无。
     * @complexity O(n)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    void insert(int index, int value) {
        if (index < 0 || index > size_) {
            throw std::out_of_range("插入位置越界");
        }

        if (size_ == capacity_) {
            resize(capacity_ == 0 ? 1 : capacity_ * 2);
        }

        // 关键步骤：从尾到头搬移元素，为 index 腾出空位。
        for (int i = size_; i > index; --i) {
            data_[i] = data_[i - 1];
        }

        data_[index] = value;
        ++size_;
        // 时间复杂度：O(n) 因为最坏情况下要移动几乎全部元素。
    }

    /**
     * @brief 删除指定下标的元素。
     * @param index 待删除元素的下标。
     * @return 被删除的元素值。
     * @complexity O(n)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    int remove_at(int index) {
        check_index(index);

        const int removed = data_[index];

        // 关键步骤：将删除位置后的元素整体左移，覆盖空洞。
        for (int i = index; i < size_ - 1; ++i) {
            data_[i] = data_[i + 1];
        }

        --size_;
        // 时间复杂度：O(n) 因为最坏情况下需要搬移尾部所有元素。
        return removed;
    }

    /**
     * @brief 访问指定下标元素（可修改）。
     * @param index 元素下标。
     * @return 对应元素的引用。
     * @complexity O(1)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    int& at(int index) {
        check_index(index);
        return data_[index];
    }

    /**
     * @brief 访问指定下标元素（只读）。
     * @param index 元素下标。
     * @return 对应元素的常量引用。
     * @complexity O(1)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    const int& at(int index) const {
        check_index(index);
        return data_[index];
    }

    /**
     * @brief 下标运算符重载（可修改）。
     * @param index 元素下标。
     * @return 对应元素的引用。
     * @complexity O(1)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    int& operator[](int index) {
        return at(index);
    }

    /**
     * @brief 下标运算符重载（只读）。
     * @param index 元素下标。
     * @return 对应元素的常量引用。
     * @complexity O(1)
     * @throws std::out_of_range 当 index 非法时抛出。
     */
    const int& operator[](int index) const {
        return at(index);
    }

    /**
     * @brief 查找目标值第一次出现的位置。
     * @param value 待查找的值。
     * @return 若找到返回下标，否则返回 -1。
     * @complexity O(n)
     * @throws 不抛出异常。
     */
    int find(int value) const {
        // 关键步骤：从头到尾线性扫描，找到第一个匹配值就返回。
        for (int i = 0; i < size_; ++i) {
            if (data_[i] == value) {
                return i;
            }
        }
        // 边界情况：若没有任何匹配元素，则返回 -1 表示不存在。
        return -1;
    }

    /**
     * @brief 清空数组中的逻辑元素。
     * @param 无。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    void clear() noexcept {
        // 关键步骤：只重置逻辑长度，不必逐个删除基础类型元素。
        size_ = 0;
    }

    /**
     * @brief 获取当前元素个数。
     * @param 无。
     * @return 当前数组长度。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    int size() const noexcept {
        return size_;
    }

    /**
     * @brief 获取当前容量。
     * @param 无。
     * @return 当前数组容量。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    int capacity() const noexcept {
        return capacity_;
    }

    /**
     * @brief 判断数组是否为空。
     * @param 无。
     * @return 为空返回 true，否则返回 false。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    bool empty() const noexcept {
        return size_ == 0;
    }

    /**
     * @brief 以易读格式输出数组内容。
     * @param label 输出前缀标签。
     * @return 无。
     * @complexity O(n)
     * @throws 可能因流输出失败抛出 std::ios_base::failure。
     */
    void print(const std::string& label = "数组") const {
        std::cout << label << " [size=" << size_ << ", capacity=" << capacity_ << "]: [";
        for (int i = 0; i < size_; ++i) {
            std::cout << data_[i];
            if (i + 1 != size_) {
                std::cout << ", ";
            }
        }
        std::cout << "]\n";
        // 时间复杂度：O(n) 因为需要遍历全部有效元素进行输出。
    }

private:
    int* data_;
    int size_;
    int capacity_;

    /**
     * @brief 扩容到底层新容量。
     * @param new_capacity 新容量，必须不小于当前长度。
     * @return 无。
     * @complexity O(n)
     * @throws std::invalid_argument 当 new_capacity 非法时抛出。
     */
    void resize(int new_capacity) {
        if (new_capacity < size_ || new_capacity <= 0) {
            throw std::invalid_argument("新容量非法");
        }

        // 关键步骤：先分配新数组，避免旧数据在复制前丢失。
        int* new_data = new int[new_capacity]{};

        // 关键步骤：把旧数组中的有效元素逐个复制到新数组。
        for (int i = 0; i < size_; ++i) {
            new_data[i] = data_[i];
        }

        // 关键步骤：释放旧内存并更新指针与容量信息。
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
        // 时间复杂度：O(n) 因为复制了 size_ 个有效元素。
    }

    /**
     * @brief 检查访问下标是否合法。
     * @param index 待检查下标。
     * @return 无。
     * @complexity O(1)
     * @throws std::out_of_range 当下标非法时抛出。
     */
    void check_index(int index) const {
        if (index < 0 || index >= size_) {
            throw std::out_of_range("数组下标越界");
        }
    }

    /**
     * @brief 交换两个动态数组的内部状态。
     * @param other 另一个动态数组对象。
     * @return 无。
     * @complexity O(1)
     * @throws 不抛出异常。
     */
    void swap(DynamicArray& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }
};

/**
 * @brief 运行动态数组的正常场景测试。
 * @param 无。
 * @return 无。
 * @complexity O(n)
 * @throws 传播内部可能出现的异常。
 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 测试动态数组的基本插入、删除、查找与拷贝\n";
    DynamicArray arr{1, 2, 3};
    arr.push_back(4);
    arr.insert(2, 99);
    arr.print("插入后的数组");

    std::cout << "删除下标 1 的元素，删除值 = " << arr.remove_at(1) << "\n";
    arr.print("删除后的数组");
    std::cout << "查找 99 的位置 = " << arr.find(99) << "\n";

    DynamicArray copied = arr;
    copied[0] = 500;
    copied.print("深拷贝后修改副本");
    arr.print("原数组应保持不变");

    DynamicArray moved = std::move(copied);
    moved.print("移动构造后的新数组");
}

/**
 * @brief 运行动态数组的边界场景测试。
 * @param 无。
 * @return 无。
 * @complexity O(n)
 * @throws 传播内部可能出现的异常。
 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 测试空数组、尾插、头插、清空等边界情况\n";
    DynamicArray arr;
    std::cout << "新建数组是否为空：" << (arr.empty() ? "是" : "否") << "\n";

    arr.push_back(10);
    arr.insert(0, 5);
    arr.insert(arr.size(), 20);
    arr.print("边界插入后的数组");

    arr.clear();
    std::cout << "清空后数组是否为空：" << (arr.empty() ? "是" : "否") << "\n";
    arr.print("清空后的数组");
}

/**
 * @brief 运行动态数组的异常场景测试。
 * @param 无。
 * @return 无。
 * @complexity O(1)
 * @throws 不主动抛出，内部异常均被捕获处理。
 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 测试非法下标与非法容量\n";

    try {
        DynamicArray bad(0);
        bad.print();
    } catch (const std::exception& e) {
        std::cout << "捕获到构造异常：" << e.what() << "\n";
    }

    try {
        DynamicArray arr{1, 2, 3};
        std::cout << arr.at(10) << "\n";
    } catch (const std::exception& e) {
        std::cout << "捕获到访问异常：" << e.what() << "\n";
    }

    try {
        DynamicArray arr{1, 2, 3};
        arr.insert(-1, 100);
    } catch (const std::exception& e) {
        std::cout << "捕获到插入异常：" << e.what() << "\n";
    }
}

/**
 * @brief 程序入口，组织三类测试。
 * @param 无。
 * @return 程序退出状态码，成功返回 0。
 * @complexity O(n)
 * @throws 不主动抛出异常。
 */
int main() {
    std::cout << "===== 动态数组参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== 动态数组参考实现测试结束 =====\n";
    return 0;
}