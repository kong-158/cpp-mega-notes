// 练习文件：循环数组队列
// notes/ 章节路径：
// 1. notes/02_data_structures/03_stack_queue.md
// 2. notes/02_data_structures/01_complexity_analysis.md
// 3. notes/03_cs106L/07_move_semantics_rvalue.md
// 4. notes/03_cs106L/08_raii_smart_pointers.md
// 核心知识点列表：
// - 队列的先进先出（FIFO）语义
// - 循环数组的逻辑下标与物理下标映射
// - 入队扩容时的数据重排
// - front / back 的 O(1) 访问
// - Rule of Five 与动态数组资源管理
// 复杂度总览表（留空让我填）：
// | 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <initializer_list>
#include <stdexcept>
#include <string>

class Queue {
public:
    Queue();
    Queue(std::initializer_list<int> init);
    Queue(const Queue& other);
    Queue(Queue&& other) noexcept;
    Queue& operator=(const Queue& other);
    Queue& operator=(Queue&& other) noexcept;
    ~Queue();

    void enqueue(int value);
    int dequeue();
    int& front();
    const int& front() const;
    int& back();
    const int& back() const;
    void clear() noexcept;
    int size() const noexcept;
    bool empty() const noexcept;
    void print(const std::string& label = "队列") const;

private:
    int* data_;
    int size_;
    int capacity_;
    int front_index_;

    int physical_index(int logical_index) const noexcept;
    void reserve(int new_capacity);
    void check_not_empty() const;
    void swap(Queue& other) noexcept;
};

Queue::Queue() : data_(nullptr), size_(0), capacity_(0), front_index_(0) {
    // TODO: 初始化空队列。
    // HINT: data_ 初始可为空指针。
    // HINT: size_、capacity_、front_index_ 都从 0 开始。
}

Queue::Queue(std::initializer_list<int> init) : data_(nullptr), size_(0), capacity_(0), front_index_(0) {
    // TODO: 按顺序把初始化列表元素依次入队。
    // HINT: 可复用 enqueue。
    // HINT: 顺序入队后，首元素应在队头。
}

Queue::Queue(const Queue& other) : data_(nullptr), size_(0), capacity_(0), front_index_(0) {
    // TODO: 深拷贝 other 的逻辑队列内容。
    // HINT: 新对象可把队头整理到物理下标 0 开始。
    // HINT: 不要直接照搬对方的环形物理布局。
}

Queue::Queue(Queue&& other) noexcept : data_(nullptr), size_(0), capacity_(0), front_index_(0) {
    // TODO: 以 O(1) 接管 other 的底层数组与元数据，并将 other 置为空。
    // HINT: 不需要逐元素复制。
    // HINT: 移动后 other.data_ 应为 nullptr。
}

Queue& Queue::operator=(const Queue& other) {
    // TODO: 处理自赋值并完成深拷贝。
    // HINT: copy-and-swap 是比较稳妥的写法。
    // HINT: 关键是保证异常安全。
    throw std::logic_error("TODO: 实现队列拷贝赋值");
}

Queue& Queue::operator=(Queue&& other) noexcept {
    // TODO: 处理自移动；释放旧数组；接管 other 的资源并重置 other。
    // HINT: delete[] data_ 可释放当前资源。
    // HINT: front_index_ 也属于需要接管的状态。
    throw std::logic_error("TODO: 实现队列移动赋值");
}

Queue::~Queue() {
    // TODO: 释放底层动态数组。
    // HINT: 使用 delete[]。
    // HINT: nullptr 上 delete[] 也是安全的。
}

void Queue::enqueue(int value) {
    // TODO: 若容量不足则扩容；然后把元素写入当前逻辑队尾位置。
    // HINT: 循环数组中队尾位置可通过物理下标映射得到。
    // HINT: 写入后记得递增 size_。
}

int Queue::dequeue() {
    // TODO: 删除队头元素并返回其值。
    // HINT: 空队列时应抛出异常。
    // HINT: 删除后 front_index_ 应循环前进。
    throw std::logic_error("TODO: 实现 dequeue");
}

int& Queue::front() {
    // TODO: 返回队头元素引用。
    // HINT: 队头的物理位置就是 front_index_。
    // HINT: 访问前先检查队列非空。
    throw std::logic_error("TODO: 实现 front (非 const)");
}

const int& Queue::front() const {
    // TODO: 返回队头元素常量引用。
    // HINT: const 版本应保持只读语义。
    // HINT: 同样先检查队列非空。
    throw std::logic_error("TODO: 实现 front (const)");
}

int& Queue::back() {
    // TODO: 返回队尾元素引用。
    // HINT: 队尾逻辑位置是 size_-1。
    // HINT: 通过 physical_index(size_-1) 可得到物理下标。
    throw std::logic_error("TODO: 实现 back (非 const)");
}

const int& Queue::back() const {
    // TODO: 返回队尾元素常量引用。
    // HINT: const 版本同样通过 logical size_-1 映射到物理下标。
    // HINT: 访问前先检查队列非空。
    throw std::logic_error("TODO: 实现 back (const)");
}

void Queue::clear() noexcept {
    // TODO: 逻辑清空队列。
    // HINT: size_ 置 0 后，front_index_ 也可复位为 0。
    // HINT: 已分配容量可以保留供后续复用。
}

int Queue::size() const noexcept {
    // TODO: 返回 size_。
    // HINT: 这是 O(1) 操作。
    // HINT: 无需遍历数组。
    return 0;
}

bool Queue::empty() const noexcept {
    // TODO: 判断队列是否为空。
    // HINT: 常用条件是 size_ == 0。
    // HINT: 应与 dequeue/front/back 的边界判断一致。
    return false;
}

void Queue::print(const std::string& label) const {
    // TODO: 按 front->back 的逻辑顺序输出队列内容。
    // HINT: 遍历逻辑下标 0 到 size_-1。
    // HINT: 每个逻辑下标都要映射成物理下标访问。
}

int Queue::physical_index(int logical_index) const noexcept {
    // TODO: 把相对于队头的逻辑偏移映射为物理数组下标。
    // HINT: 典型写法与取模运算有关。
    // HINT: front_index_ 表示当前队头位置。
    return 0;
}

void Queue::reserve(int new_capacity) {
    // TODO: 当 new_capacity 更大时，分配新数组并按逻辑顺序复制元素。
    // HINT: 复制后可把 front_index_ 重置为 0。
    // HINT: 注意原数组可能是环状分布的。
}

void Queue::check_not_empty() const {
    // TODO: 检查队列是否非空。
    // HINT: 若 empty() 为 true，则抛出 std::out_of_range。
    // HINT: 该辅助函数可复用于 dequeue/front/back。
}

void Queue::swap(Queue& other) noexcept {
    // TODO: 交换 data_、size_、capacity_、front_index_。
    // HINT: 可使用 std::swap。
    // HINT: 常用于 copy-and-swap 实现。
}

int main() {
    // 测试用例输入数据（正常）：{1, 2, 3}，enqueue(4)，enqueue(5)，front()，back()，dequeue()
    // 预期输出提示：队列遵循先进先出；首尾访问正确；拷贝后修改副本不影响原队列。

    // 测试用例输入数据（边界）：空队列，enqueue(10)，dequeue()，随后进行“出队后再入队”的循环使用
    // 预期输出提示：单元素队列删除后能恢复为空；循环数组下标更新正确。

    // 测试用例输入数据（异常）：dequeue() on empty queue；front() on empty queue；back() on empty queue
    // 预期输出提示：应抛出空队列相关异常并打印异常信息。

    return 0;
}