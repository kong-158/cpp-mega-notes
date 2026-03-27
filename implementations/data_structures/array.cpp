// 练习文件：动态数组
// notes/ 章节路径：
// 1. notes/02_data_structures/02_arrays_linked_lists.md
// 2. notes/02_data_structures/01_complexity_analysis.md
// 3. notes/03_cs106L/07_move_semantics_rvalue.md
// 4. notes/03_cs106L/08_raii_smart_pointers.md
// 核心知识点列表：
// - 动态数组的底层连续内存模型
// - 扩容策略与均摊复杂度
// - Rule of Five（构造、析构、拷贝、移动、赋值）
// - 越界检查与异常处理
// - 插入删除时的元素搬移
// 复杂度总览表（留空让我填）：
// | 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <initializer_list>
#include <stdexcept>
#include <string>

class DynamicArray {
public:
    DynamicArray();
    explicit DynamicArray(int capacity);
    DynamicArray(std::initializer_list<int> init);
    DynamicArray(const DynamicArray& other);
    DynamicArray(DynamicArray&& other) noexcept;
    DynamicArray& operator=(const DynamicArray& other);
    DynamicArray& operator=(DynamicArray&& other) noexcept;
    ~DynamicArray();

    void push_back(int value);
    void insert(int index, int value);
    int remove_at(int index);
    int& at(int index);
    const int& at(int index) const;
    int& operator[](int index);
    const int& operator[](int index) const;
    int find(int value) const;
    void clear() noexcept;
    int size() const noexcept;
    int capacity() const noexcept;
    bool empty() const noexcept;
    void print(const std::string& label = "数组") const;

private:
    int* data_;
    int size_;
    int capacity_;

    void resize(int new_capacity);
    void check_index(int index) const;
    void swap(DynamicArray& other) noexcept;
};

DynamicArray::DynamicArray() : data_(nullptr), size_(0), capacity_(0) {
    // TODO: 调用统一的初始化策略，创建一个默认容量的空数组。
    // HINT: 可以考虑委托构造，避免重复初始化逻辑。
    // HINT: 默认容量不宜为 0，否则第一次插入需要特殊判断。
}

DynamicArray::DynamicArray(int capacity) : data_(nullptr), size_(0), capacity_(0) {
    // TODO: 检查容量是否合法；分配连续内存；初始化成员变量。
    // HINT: capacity <= 0 时应考虑抛出异常。
    // HINT: new[] 后别忘了同步更新 capacity_。
}

DynamicArray::DynamicArray(std::initializer_list<int> init) : data_(nullptr), size_(0), capacity_(0) {
    // TODO: 根据初始化列表大小分配空间，并按顺序复制元素。
    // HINT: 空初始化列表也要保证对象处于可继续使用的合法状态。
    // HINT: size_ 表示有效元素数，不一定等于 capacity_。
}

DynamicArray::DynamicArray(const DynamicArray& other) : data_(nullptr), size_(0), capacity_(0) {
    // TODO: 深拷贝 other 的底层数组和元数据。
    // HINT: 拷贝后两个对象不能共享同一块 data_。
    // HINT: 只需要复制有效元素，但容量信息也要保留。
}

DynamicArray::DynamicArray(DynamicArray&& other) noexcept : data_(nullptr), size_(0), capacity_(0) {
    // TODO: 接管 other 的资源，并把 other 置为空状态。
    // HINT: 移动构造通常只交换/转移指针，不做深拷贝。
    // HINT: 被移动对象仍需能安全析构。
}

DynamicArray& DynamicArray::operator=(const DynamicArray& other) {
    // TODO: 处理自赋值；完成深拷贝；保证异常安全。
    // HINT: 可以考虑复制并交换（copy-and-swap）写法。
    // HINT: 先分配新资源，再释放旧资源更安全。
    throw std::logic_error("TODO: 实现拷贝赋值运算符");
}

DynamicArray& DynamicArray::operator=(DynamicArray&& other) noexcept {
    // TODO: 处理自移动；释放当前资源；接管 other 的资源。
    // HINT: 先 delete[] 当前 data_，避免内存泄漏。
    // HINT: 接管后要把 other 清空到安全状态。
    throw std::logic_error("TODO: 实现移动赋值运算符");
}

DynamicArray::~DynamicArray() {
    // TODO: 释放 data_ 指向的动态数组资源。
    // HINT: delete[] 与 new[] 必须配对使用。
    // HINT: 空指针 delete[] 是安全的。
}

void DynamicArray::push_back(int value) {
    // TODO: 判断是否需要扩容；在末尾写入新元素；更新 size_。
    // HINT: size_ == capacity_ 时通常需要扩容。
    // HINT: 扩容倍率可考虑翻倍，以获得更好的均摊复杂度。
}

void DynamicArray::insert(int index, int value) {
    // TODO: 检查插入位置；必要时扩容；将 [index, size_-1] 整体右移；写入 value。
    // HINT: 允许 index == size_，这相当于尾插。
    // HINT: 搬移元素时应从后往前，避免覆盖原值。
}

int DynamicArray::remove_at(int index) {
    // TODO: 检查下标；保存被删除值；将后续元素左移；更新 size_ 并返回删除值。
    // HINT: 左移区间通常是 [index+1, size_-1]。
    // HINT: 注意最后一个元素删除时循环边界。
    throw std::logic_error("TODO: 实现 remove_at");
}

int& DynamicArray::at(int index) {
    // TODO: 做越界检查并返回对应元素引用。
    // HINT: 引用返回值允许调用者直接修改元素。
    // HINT: 可以复用 check_index()。
    throw std::logic_error("TODO: 实现 at (非 const)");
}

const int& DynamicArray::at(int index) const {
    // TODO: 做越界检查并返回对应元素常量引用。
    // HINT: const 版本与非 const 版本逻辑几乎一致。
    // HINT: 常量引用可避免不必要复制。
    throw std::logic_error("TODO: 实现 at (const)");
}

int& DynamicArray::operator[](int index) {
    // TODO: 复用 at() 返回可修改引用。
    // HINT: 若你希望保留安全检查，可直接调用 at(index)。
    // HINT: 注意返回类型是引用。
    throw std::logic_error("TODO: 实现 operator[] (非 const)");
}

const int& DynamicArray::operator[](int index) const {
    // TODO: 复用 at() 返回只读引用。
    // HINT: const 重载要与非 const 重载配套出现。
    // HINT: 若调用 at()，会自动复用边界检查逻辑。
    throw std::logic_error("TODO: 实现 operator[] (const)");
}

int DynamicArray::find(int value) const {
    // TODO: 线性扫描数组，找到第一个等于 value 的位置并返回；否则返回 -1。
    // HINT: 可以从 0 遍历到 size_-1。
    // HINT: 没找到时常用 -1 表示不存在。
    throw std::logic_error("TODO: 实现 find");
}

void DynamicArray::clear() noexcept {
    // TODO: 将逻辑长度重置为 0。
    // HINT: 基础类型数组通常无需逐个析构。
    // HINT: clear 不一定要释放 capacity_。
}

int DynamicArray::size() const noexcept {
    // TODO: 返回当前有效元素个数。
    // HINT: 这是 O(1) 的直接访问。
    // HINT: size_ 与 capacity_ 含义不同。
    return 0;
}

int DynamicArray::capacity() const noexcept {
    // TODO: 返回当前底层容量。
    // HINT: capacity_ 描述可容纳元素上限。
    // HINT: 不需要遍历计算。
    return 0;
}

bool DynamicArray::empty() const noexcept {
    // TODO: 判断 size_ 是否为 0。
    // HINT: 这是最常见的空容器判定方式。
    // HINT: 返回布尔表达式即可。
    return false;
}

void DynamicArray::print(const std::string& label) const {
    // TODO: 按格式输出数组内容，便于调试和测试。
    // HINT: 可先输出 label，再输出 size/capacity 与元素序列。
    // HINT: 注意处理空数组时的输出格式。
}

void DynamicArray::resize(int new_capacity) {
    // TODO: 检查新容量合法性；分配新数组；复制旧元素；释放旧数组；更新成员。
    // HINT: 新容量通常不能小于当前 size_。
    // HINT: 复制完成前不要先释放旧 data_。
}

void DynamicArray::check_index(int index) const {
    // TODO: 若 index 不在 [0, size_) 内，则抛出越界异常。
    // HINT: 访问函数与删除函数都可复用这里的检查。
    // HINT: 注意 index 可能小于 0。
}

void DynamicArray::swap(DynamicArray& other) noexcept {
    // TODO: 交换两个对象的 data_、size_、capacity_。
    // HINT: std::swap 可以直接用于基础成员和指针成员。
    // HINT: 这是 copy-and-swap 的关键辅助函数。
}

int main() {
    // 测试用例输入数据（正常）：{1, 2, 3}，依次 push_back(4), insert(2, 99), remove_at(1)
    // 预期输出提示：数组内容应按插入/删除后的顺序变化；find(99) 返回正确下标。

    // 测试用例输入数据（边界）：空数组；insert(0, 5)；insert(size, 20)；clear()
    // 预期输出提示：空数组可安全操作；首尾边界插入成功；clear 后 empty() 为 true。

    // 测试用例输入数据（异常）：capacity = 0；at(10)；insert(-1, 100)
    // 预期输出提示：应抛出对应异常并打印异常信息。

    return 0;
}