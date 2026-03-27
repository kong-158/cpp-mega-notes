// 练习文件：最大堆
// notes/ 章节路径：
// 1. notes/02_data_structures/05_heap_priority_queue.md
// 2. notes/02_data_structures/04_trees_bst.md
// 3. notes/02_data_structures/01_complexity_analysis.md
// 4. notes/03_cs106L/07_move_semantics_rvalue.md
// 核心知识点列表：
// - 完全二叉树的数组存储
// - 父子下标关系与上滤/下滤
// - push / pop 如何维护堆序性质
// - Rule of Five 与动态数组资源管理
// - 优先队列和堆顶访问语义
// 复杂度总览表（留空让我填）：
// | 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <initializer_list>
#include <stdexcept>
#include <string>

class MaxHeap {
public:
    MaxHeap();
    MaxHeap(std::initializer_list<int> init);
    MaxHeap(const MaxHeap& other);
    MaxHeap(MaxHeap&& other) noexcept;
    MaxHeap& operator=(const MaxHeap& other);
    MaxHeap& operator=(MaxHeap&& other) noexcept;
    ~MaxHeap();

    void push(int value);
    int pop();
    int& top();
    const int& top() const;
    void clear() noexcept;
    int size() const noexcept;
    bool empty() const noexcept;
    void print(const std::string& label = "最大堆") const;

private:
    int* data_;
    int size_;
    int capacity_;

    void reserve(int new_capacity);
    void sift_up(int index);
    void sift_down(int index);
    void check_not_empty() const;
    void swap(MaxHeap& other) noexcept;
};

MaxHeap::MaxHeap() : data_(nullptr), size_(0), capacity_(0) {
    // TODO: 初始化空堆。
    // HINT: data_ 可设为空指针。
    // HINT: size_ 与 capacity_ 从 0 开始。
}

MaxHeap::MaxHeap(std::initializer_list<int> init) : data_(nullptr), size_(0), capacity_(0) {
    // TODO: 依次将初始化列表中的元素插入堆中。
    // HINT: 可复用 push。
    // HINT: 每次插入后都要保持最大堆性质。
}

MaxHeap::MaxHeap(const MaxHeap& other) : data_(nullptr), size_(0), capacity_(0) {
    // TODO: 深拷贝对方的底层数组。
    // HINT: 堆的数组表示可以直接复制。
    // HINT: 新对象必须拥有独立数组。
}

MaxHeap::MaxHeap(MaxHeap&& other) noexcept : data_(nullptr), size_(0), capacity_(0) {
    // TODO: 以 O(1) 接管 other 的底层数组和元数据。
    // HINT: 不需要重新建堆。
    // HINT: 接管后应将 other 重置为空状态。
}

MaxHeap& MaxHeap::operator=(const MaxHeap& other) {
    // TODO: 处理自赋值并完成深拷贝。
    // HINT: copy-and-swap 是稳妥方案。
    // HINT: 注意异常安全和资源释放。
    throw std::logic_error("TODO: 实现堆拷贝赋值");
}

MaxHeap& MaxHeap::operator=(MaxHeap&& other) noexcept {
    // TODO: 处理自移动；释放旧资源；接管 other 的资源。
    // HINT: 先 delete[] data_。
    // HINT: 接管后别忘了清空 other。
    throw std::logic_error("TODO: 实现堆移动赋值");
}

MaxHeap::~MaxHeap() {
    // TODO: 释放底层动态数组。
    // HINT: 使用 delete[]。
    // HINT: nullptr 删除是安全的。
}

void MaxHeap::push(int value) {
    // TODO: 必要时扩容；把值放到数组末尾；执行上滤。
    // HINT: 新元素初始位置通常是 size_。
    // HINT: 上滤时与父节点比较并交换。
}

int MaxHeap::pop() {
    // TODO: 删除并返回堆顶最大值。
    // HINT: 空堆时应抛出异常。
    // HINT: 用最后一个元素补根，再执行下滤。
    throw std::logic_error("TODO: 实现 pop");
}

int& MaxHeap::top() {
    // TODO: 返回堆顶元素引用。
    // HINT: 最大堆的堆顶位于下标 0。
    // HINT: 访问前先检查非空。
    throw std::logic_error("TODO: 实现 top (非 const)");
}

const int& MaxHeap::top() const {
    // TODO: 返回堆顶元素常量引用。
    // HINT: const 版本保持只读语义。
    // HINT: 同样先检查非空。
    throw std::logic_error("TODO: 实现 top (const)");
}

void MaxHeap::clear() noexcept {
    // TODO: 逻辑清空堆。
    // HINT: 通常只需把 size_ 设为 0。
    // HINT: 已分配容量可保留复用。
}

int MaxHeap::size() const noexcept {
    // TODO: 返回 size_。
    // HINT: O(1) 直接返回。
    // HINT: 无需遍历。
    return 0;
}

bool MaxHeap::empty() const noexcept {
    // TODO: 判断堆是否为空。
    // HINT: 常用条件是 size_ == 0。
    // HINT: 应与 top/pop 边界判断一致。
    return false;
}

void MaxHeap::print(const std::string& label) const {
    // TODO: 输出堆的数组表示。
    // HINT: 线性遍历 data_[0..size_-1]。
    // HINT: 空堆时可输出 (empty)。
}

void MaxHeap::reserve(int new_capacity) {
    // TODO: 分配更大的新数组并复制旧元素。
    // HINT: new_capacity 需要大于当前 capacity_。
    // HINT: 复制后别忘了 delete[] 旧数组。
}

void MaxHeap::sift_up(int index) {
    // TODO: 当前结点大于父结点时，持续上移。
    // HINT: 父结点下标通常是 (index - 1) / 2。
    // HINT: 到达根或堆序满足时停止。
}

void MaxHeap::sift_down(int index) {
    // TODO: 从当前结点向下调整，使其与左右孩子满足最大堆性质。
    // HINT: 先找左右孩子中更大的那个。
    // HINT: 若当前结点已经最大，则停止。
}

void MaxHeap::check_not_empty() const {
    // TODO: 检查堆是否非空。
    // HINT: 若 empty() 为 true，应抛出 std::out_of_range。
    // HINT: 可被 top/pop 复用。
}

void MaxHeap::swap(MaxHeap& other) noexcept {
    // TODO: 交换 data_、size_、capacity_。
    // HINT: 可使用 std::swap。
    // HINT: 常用于 copy-and-swap。
}

int main() {
    // 测试用例输入数据（正常）：{3,10,5,8,2}，push(12)，push(7)，top()，pop()
    // 预期输出提示：堆顶始终为当前最大值；弹出后堆序仍正确；拷贝后修改副本不影响原堆。

    // 测试用例输入数据（边界）：空堆，push(42)，pop()，clear()，重新插入多个元素
    // 预期输出提示：单元素堆删除后恢复为空；clear 后可继续正常使用。

    // 测试用例输入数据（异常）：pop() on empty heap；top() on empty heap
    // 预期输出提示：应抛出空堆相关异常并打印异常信息。

    return 0;
}