// 练习文件：顺序栈
// notes/ 章节路径：
// 1. notes/02_data_structures/03_stack_queue.md
// 2. notes/02_data_structures/01_complexity_analysis.md
// 3. notes/03_cs106L/07_move_semantics_rvalue.md
// 4. notes/03_cs106L/08_raii_smart_pointers.md
// 核心知识点列表：
// - 栈的后进先出（LIFO）语义
// - 动态数组扩容与均摊复杂度
// - 栈顶元素定位与边界检查
// - Rule of Five 与动态数组资源管理
// - clear 的逻辑清空与容量复用
// 复杂度总览表（留空让我填）：
// | 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <initializer_list>
#include <stdexcept>
#include <string>

class Stack {
public:
    Stack();
    Stack(std::initializer_list<int> init);
    Stack(const Stack& other);
    Stack(Stack&& other) noexcept;
    Stack& operator=(const Stack& other);
    Stack& operator=(Stack&& other) noexcept;
    ~Stack();

    void push(int value);
    int pop();
    int& top();
    const int& top() const;
    void clear() noexcept;
    int size() const noexcept;
    bool empty() const noexcept;
    void print(const std::string& label = "栈") const;

private:
    int* data_;
    int size_;
    int capacity_;

    void reserve(int new_capacity);
    void check_not_empty() const;
    void swap(Stack& other) noexcept;
};

Stack::Stack() : data_(nullptr), size_(0), capacity_(0) {
    // TODO: 初始化空栈。
    // HINT: data_ 初始可为空指针。
    // HINT: size_ 与 capacity_ 都应从 0 开始。
}

Stack::Stack(std::initializer_list<int> init) : data_(nullptr), size_(0), capacity_(0) {
    // TODO: 按顺序将初始化列表中的元素压入栈中。
    // HINT: 可以直接复用 push。
    // HINT: 顺序压入后，最后一个元素会位于栈顶。
}

Stack::Stack(const Stack& other) : data_(nullptr), size_(0), capacity_(0) {
    // TODO: 深拷贝 other 的底层数组与元素。
    // HINT: 先分配足够容量，再逐个复制元素。
    // HINT: 新对象必须拥有独立数组。
}

Stack::Stack(Stack&& other) noexcept : data_(nullptr), size_(0), capacity_(0) {
    // TODO: 以 O(1) 接管 other 的底层数组资源，并将 other 置为空。
    // HINT: 不需要逐元素复制。
    // HINT: 移动后 other.data_ 应为 nullptr。
}

Stack& Stack::operator=(const Stack& other) {
    // TODO: 处理自赋值并完成深拷贝。
    // HINT: copy-and-swap 是常见稳定写法。
    // HINT: 关键是避免内存泄漏与部分赋值状态。
    throw std::logic_error("TODO: 实现栈拷贝赋值");
}

Stack& Stack::operator=(Stack&& other) noexcept {
    // TODO: 处理自移动；释放旧数组；接管 other 的数组和元数据。
    // HINT: delete[] data_ 可释放旧资源。
    // HINT: 接管后别忘了将 other 重置为空状态。
    throw std::logic_error("TODO: 实现栈移动赋值");
}

Stack::~Stack() {
    // TODO: 释放底层动态数组。
    // HINT: 对应的释放方式是 delete[]。
    // HINT: nullptr 上 delete[] 也是安全的。
}

void Stack::push(int value) {
    // TODO: 若容量不足则扩容，然后把元素写入栈顶上方位置。
    // HINT: size_ == capacity_ 时应先 reserve。
    // HINT: 写入后再递增 size_。
}

int Stack::pop() {
    // TODO: 检查空栈；弹出栈顶元素并返回。
    // HINT: 可先 --size_，再返回原栈顶位置的值。
    // HINT: 空栈时应抛出异常。
    throw std::logic_error("TODO: 实现 pop");
}

int& Stack::top() {
    // TODO: 返回栈顶元素引用。
    // HINT: 栈顶位置通常是 size_ - 1。
    // HINT: 访问前先检查栈非空。
    throw std::logic_error("TODO: 实现 top (非 const)");
}

const int& Stack::top() const {
    // TODO: 返回栈顶元素常量引用。
    // HINT: const 版本应保持只读语义。
    // HINT: 同样先检查栈非空。
    throw std::logic_error("TODO: 实现 top (const)");
}

void Stack::clear() noexcept {
    // TODO: 逻辑清空栈。
    // HINT: 顺序栈可直接把 size_ 设为 0。
    // HINT: 可以保留已分配容量供后续复用。
}

int Stack::size() const noexcept {
    // TODO: 返回 size_。
    // HINT: 这是 O(1) 操作。
    // HINT: 不需要遍历。
    return 0;
}

bool Stack::empty() const noexcept {
    // TODO: 判断栈是否为空。
    // HINT: 常用条件是 size_ == 0。
    // HINT: 应与 top()/pop() 的边界判断保持一致。
    return false;
}

void Stack::print(const std::string& label) const {
    // TODO: 按 top->bottom 的顺序输出栈内容。
    // HINT: 可从 size_-1 逆序遍历到 0。
    // HINT: 空栈时可输出 (empty)。
}

void Stack::reserve(int new_capacity) {
    // TODO: 当 new_capacity 更大时，分配新数组并复制旧元素。
    // HINT: 复制完成后记得 delete[] 旧数组。
    // HINT: capacity_ 最后应更新为新容量。
}

void Stack::check_not_empty() const {
    // TODO: 检查栈是否非空。
    // HINT: 若 empty() 为 true，则抛出 std::out_of_range。
    // HINT: 该辅助函数可复用于 top()/pop()。
}

void Stack::swap(Stack& other) noexcept {
    // TODO: 交换 data_、size_、capacity_。
    // HINT: 可使用 std::swap。
    // HINT: 常用于 copy-and-swap 实现。
}

int main() {
    // 测试用例输入数据（正常）：{1, 2, 3}，push(4)，push(5)，top()，pop()
    // 预期输出提示：栈遵循后进先出；栈顶访问正确；拷贝后修改副本不影响原栈。

    // 测试用例输入数据（边界）：空栈，push(10)，pop()，clear()，重新压入多个元素
    // 预期输出提示：单元素栈删除后能恢复为空；clear 后 size 为 0 且可继续使用。

    // 测试用例输入数据（异常）：pop() on empty stack；top() on empty stack
    // 预期输出提示：应抛出空栈相关异常并打印异常信息。

    return 0;
}