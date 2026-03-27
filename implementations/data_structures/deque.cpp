// 练习文件：双端队列（循环动态数组）
// notes/ 章节路径：
// 1. notes/02_data_structures/03_stack_queue.md
// 2. notes/02_data_structures/01_complexity_analysis.md
// 3. notes/03_cs106L/07_move_semantics_rvalue.md
// 4. notes/03_cs106L/08_raii_smart_pointers.md
// 核心知识点列表：
// - 双端队列在两端进行 O(1) 均摊插入/删除
// - 循环数组的逻辑顺序与物理下标映射
// - 扩容时如何重排环状数据
// - Rule of Five 与动态资源管理
// - 边界条件：空容器、单元素、回绕
// 复杂度总览表（留空让我填）：
// | 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <initializer_list>
#include <stdexcept>
#include <string>

class Deque {
public:
    Deque();
    Deque(std::initializer_list<int> init);
    Deque(const Deque& other);
    Deque(Deque&& other) noexcept;
    Deque& operator=(const Deque& other);
    Deque& operator=(Deque&& other) noexcept;
    ~Deque();

    void push_front(int value);
    void push_back(int value);
    int pop_front();
    int pop_back();
    int& front();
    const int& front() const;
    int& back();
    const int& back() const;
    void clear() noexcept;
    int size() const noexcept;
    bool empty() const noexcept;
    void print(const std::string& label = "双端队列") const;

private:
    int* data_;
    int size_;
    int capacity_;
    int front_index_;

    int physical_index(int logical_index) const noexcept;
    void ensure_capacity_for_insert();
    void reserve(int new_capacity);
    void check_not_empty() const;
    void swap(Deque& other) noexcept;
};

Deque::Deque() : data_(nullptr), size_(0), capacity_(0), front_index_(0) {
    // TODO: 初始化空双端队列。
    // HINT: data_ 可先设为空指针。
    // HINT: size_、capacity_、front_index_ 都从 0 开始。
}

Deque::Deque(std::initializer_list<int> init) : data_(nullptr), size_(0), capacity_(0), front_index_(0) {
    // TODO: 按顺序将初始化列表元素依次插入到队尾。
    // HINT: 可以复用 push_back。
    // HINT: 最终逻辑顺序应与初始化列表一致。
}

Deque::Deque(const Deque& other) : data_(nullptr), size_(0), capacity_(0), front_index_(0) {
    // TODO: 深拷贝 other 的逻辑序列。
    // HINT: 可以把新对象的队头整理到物理下标 0。
    // HINT: 不要直接照搬对方的环状物理布局。
}

Deque::Deque(Deque&& other) noexcept : data_(nullptr), size_(0), capacity_(0), front_index_(0) {
    // TODO: 以 O(1) 接管 other 的底层数组和元数据，并将 other 置为空。
    // HINT: 不需要逐元素复制。
    // HINT: front_index_ 也属于需要接管的状态。
}

Deque& Deque::operator=(const Deque& other) {
    // TODO: 处理自赋值并完成深拷贝。
    // HINT: copy-and-swap 是常见稳定写法。
    // HINT: 重点是异常安全和资源管理。
    throw std::logic_error("TODO: 实现双端队列拷贝赋值");
}

Deque& Deque::operator=(Deque&& other) noexcept {
    // TODO: 处理自移动；释放旧资源；接管 other 的资源并重置 other。
    // HINT: 先考虑 delete[] data_。
    // HINT: 接管后别忘了重置 other。
    throw std::logic_error("TODO: 实现双端队列移动赋值");
}

Deque::~Deque() {
    // TODO: 释放底层动态数组。
    // HINT: 使用 delete[]。
    // HINT: nullptr 上 delete[] 也是安全的。
}

void Deque::push_front(int value) {
    // TODO: 必要时扩容；将队头向前移动一个位置；写入新值。
    // HINT: 队头前移时要处理数组回绕。
    // HINT: 写入后记得递增 size_。
}

void Deque::push_back(int value) {
    // TODO: 必要时扩容；将新值写入逻辑队尾位置。
    // HINT: 队尾可通过 physical_index(size_) 计算。
    // HINT: 写入后记得递增 size_。
}

int Deque::pop_front() {
    // TODO: 删除并返回队头元素。
    // HINT: 空容器时应抛出异常。
    // HINT: 删除后 front_index_ 需要向后移动。
    throw std::logic_error("TODO: 实现 pop_front");
}

int Deque::pop_back() {
    // TODO: 删除并返回队尾元素。
    // HINT: 队尾逻辑位置是 size_ - 1。
    // HINT: 删除最后一个元素后可考虑复位 front_index_。
    throw std::logic_error("TODO: 实现 pop_back");
}

int& Deque::front() {
    // TODO: 返回队头元素引用。
    // HINT: 队头物理位置就是 front_index_。
    // HINT: 访问前先检查非空。
    throw std::logic_error("TODO: 实现 front (非 const)");
}

const int& Deque::front() const {
    // TODO: 返回队头元素常量引用。
    // HINT: const 版本保持只读语义。
    // HINT: 同样先检查非空。
    throw std::logic_error("TODO: 实现 front (const)");
}

int& Deque::back() {
    // TODO: 返回队尾元素引用。
    // HINT: 先求逻辑下标 size_-1 对应的物理位置。
    // HINT: 访问前先检查非空。
    throw std::logic_error("TODO: 实现 back (非 const)");
}

const int& Deque::back() const {
    // TODO: 返回队尾元素常量引用。
    // HINT: const 版本与非 const 版本思路相同。
    // HINT: 同样先检查非空。
    throw std::logic_error("TODO: 实现 back (const)");
}

void Deque::clear() noexcept {
    // TODO: 逻辑清空双端队列。
    // HINT: size_ 置 0 即可。
    // HINT: front_index_ 通常也可以复位为 0。
}

int Deque::size() const noexcept {
    // TODO: 返回 size_。
    // HINT: 这是 O(1) 操作。
    // HINT: 不需要遍历。
    return 0;
}

bool Deque::empty() const noexcept {
    // TODO: 判断双端队列是否为空。
    // HINT: 常见条件为 size_ == 0。
    // HINT: 应与 pop/front/back 的边界判断一致。
    return false;
}

void Deque::print(const std::string& label) const {
    // TODO: 按 front->back 的逻辑顺序输出内容。
    // HINT: 遍历逻辑下标 0 到 size_-1。
    // HINT: 每次访问前都先映射为物理下标。
}

int Deque::physical_index(int logical_index) const noexcept {
    // TODO: 将逻辑下标映射为真实物理下标。
    // HINT: 需要结合 front_index_ 与取模运算。
    // HINT: 逻辑下标 0 对应当前队头。
    return 0;
}

void Deque::ensure_capacity_for_insert() {
    // TODO: 若 size_ == capacity_，则扩容。
    // HINT: 空容器首次扩容可给一个小的初始容量。
    // HINT: 通常采用倍增策略。
}

void Deque::reserve(int new_capacity) {
    // TODO: 当 new_capacity 更大时，分配新数组并按逻辑顺序复制数据。
    // HINT: 复制后可将 front_index_ 重置为 0。
    // HINT: 注意旧数组可能是环状分布的。
}

void Deque::check_not_empty() const {
    // TODO: 检查容器是否非空。
    // HINT: 若 empty() 为 true，则抛出 std::out_of_range。
    // HINT: 可被 pop/front/back 复用。
}

void Deque::swap(Deque& other) noexcept {
    // TODO: 交换 data_、size_、capacity_、front_index_。
    // HINT: 可使用 std::swap。
    // HINT: 常用于 copy-and-swap。
}

int main() {
    // 测试用例输入数据（正常）：{2,3,4}，push_front(1)，push_back(5)，front()，back()，pop_front()，pop_back()
    // 预期输出提示：双端插入删除顺序正确；首尾访问正确；拷贝后修改副本不影响原对象。

    // 测试用例输入数据（边界）：空双端队列，push_back(10)，pop_front()，随后执行先删头再头插/尾插制造回绕
    // 预期输出提示：单元素删除后恢复为空；循环数组回绕逻辑正确。

    // 测试用例输入数据（异常）：pop_front() on empty deque；pop_back() on empty deque；front() on empty deque
    // 预期输出提示：应抛出空双端队列相关异常并打印异常信息。

    return 0;
}