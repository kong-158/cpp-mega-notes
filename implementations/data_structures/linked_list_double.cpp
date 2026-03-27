// 练习文件：双向链表
// notes/ 章节路径：
// 1. notes/02_data_structures/02_arrays_linked_lists.md
// 2. notes/04_cs106B/04_pointer_structures.md
// 3. notes/03_cs106L/07_move_semantics_rvalue.md
// 4. notes/03_cs106L/08_raii_smart_pointers.md
// 核心知识点列表：
// - 双向链表的 prev / next 双链接维护
// - 首尾插删的 O(1) 实现
// - 中间插入删除时的双向指针修复
// - Rule of Five 与资源所有权转移
// - 从头/尾选择更近方向遍历优化访问
// 复杂度总览表（留空让我填）：
// | 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <initializer_list>
#include <stdexcept>
#include <string>

class DoubleLinkedList {
private:
    struct Node {
        int value;
        Node* prev;
        Node* next;
        Node(int v, Node* p = nullptr, Node* n = nullptr);
    };

public:
    DoubleLinkedList();
    DoubleLinkedList(std::initializer_list<int> init);
    DoubleLinkedList(const DoubleLinkedList& other);
    DoubleLinkedList(DoubleLinkedList&& other) noexcept;
    DoubleLinkedList& operator=(const DoubleLinkedList& other);
    DoubleLinkedList& operator=(DoubleLinkedList&& other) noexcept;
    ~DoubleLinkedList();

    void push_front(int value);
    void push_back(int value);
    int pop_front();
    int pop_back();
    void insert_at(int index, int value);
    int remove_at(int index);
    int& at(int index);
    const int& at(int index) const;
    int find(int value) const noexcept;
    void clear() noexcept;
    int size() const noexcept;
    bool empty() const noexcept;
    void print(const std::string& label = "双向链表") const;

private:
    Node* head_;
    Node* tail_;
    int size_;

    Node* node_at(int index);
    const Node* node_at(int index) const;
    void check_index(int index) const;
    void swap(DoubleLinkedList& other) noexcept;
};

DoubleLinkedList::Node::Node(int v, Node* p, Node* n) : value(v), prev(p), next(n) {
    // TODO: 初始化双向链表结点。
    // HINT: 使用成员初始化列表最直接。
    // HINT: prev 和 next 分别表示前驱与后继。
}

DoubleLinkedList::DoubleLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {
    // TODO: 初始化为空双向链表。
    // HINT: 头尾指针都应为空。
    // HINT: size_ 初始为 0。
}

DoubleLinkedList::DoubleLinkedList(std::initializer_list<int> init) : head_(nullptr), tail_(nullptr), size_(0) {
    // TODO: 按顺序把初始化列表中的元素尾插到链表中。
    // HINT: push_back 有助于保持原始顺序。
    // HINT: 开始前对象应先是合法空链表。
}

DoubleLinkedList::DoubleLinkedList(const DoubleLinkedList& other) : head_(nullptr), tail_(nullptr), size_(0) {
    // TODO: 深拷贝 other 的全部结点。
    // HINT: 每个新结点都需要独立分配。
    // HINT: 可以顺序遍历 other 并 push_back。
}

DoubleLinkedList::DoubleLinkedList(DoubleLinkedList&& other) noexcept : head_(nullptr), tail_(nullptr), size_(0) {
    // TODO: 以 O(1) 接管 other 的资源，并将 other 清空。
    // HINT: 移动后 other.head_ / other.tail_ 应为 nullptr。
    // HINT: 不需要逐结点复制。
}

DoubleLinkedList& DoubleLinkedList::operator=(const DoubleLinkedList& other) {
    // TODO: 处理自赋值并完成深拷贝。
    // HINT: copy-and-swap 仍然适用于链表类。
    // HINT: 关键是避免资源泄漏和部分赋值状态。
    throw std::logic_error("TODO: 实现双向链表拷贝赋值");
}

DoubleLinkedList& DoubleLinkedList::operator=(DoubleLinkedList&& other) noexcept {
    // TODO: 处理自移动；清理当前资源；接管 other 资源并置空 other。
    // HINT: clear() 可先释放旧结点。
    // HINT: 接管后别忘了更新 size_。
    throw std::logic_error("TODO: 实现双向链表移动赋值");
}

DoubleLinkedList::~DoubleLinkedList() {
    // TODO: 释放所有结点。
    // HINT: 可以直接复用 clear()。
    // HINT: 双向链表清理时从头往后删即可。
}

void DoubleLinkedList::push_front(int value) {
    // TODO: 在头部插入新结点，并维护相邻结点的 prev / next。
    // HINT: 新头结点的 next 指向旧 head_。
    // HINT: 空链表时 tail_ 也应同步更新。
}

void DoubleLinkedList::push_back(int value) {
    // TODO: 在尾部插入新结点，并维护 tail_。
    // HINT: 新尾结点的 prev 指向旧 tail_。
    // HINT: 空链表时 head_ 也应同步更新。
}

int DoubleLinkedList::pop_front() {
    // TODO: 删除头结点并返回其值，维护新的 head_ 和 prev 指针。
    // HINT: 空链表时应抛出异常。
    // HINT: 删除唯一结点后 head_ 和 tail_ 都要置空。
    throw std::logic_error("TODO: 实现 pop_front");
}

int DoubleLinkedList::pop_back() {
    // TODO: 删除尾结点并返回其值，维护新的 tail_ 和 next 指针。
    // HINT: 空链表时应抛出异常。
    // HINT: 删除唯一结点后 head_ 和 tail_ 都要置空。
    throw std::logic_error("TODO: 实现 pop_back");
}

void DoubleLinkedList::insert_at(int index, int value) {
    // TODO: 检查 index；处理头尾特例；定位当前结点并插入新结点。
    // HINT: 中间插入时要同时修复前驱和后继两个方向的链接。
    // HINT: 允许 index == size_ 表示尾插。
}

int DoubleLinkedList::remove_at(int index) {
    // TODO: 检查 index；处理首尾特例；断开目标结点并返回其值。
    // HINT: 若 index 为 0 或 size_-1，可分别复用 pop_front/pop_back。
    // HINT: 中间删除时 prev->next 和 next->prev 都要更新。
    throw std::logic_error("TODO: 实现 remove_at");
}

int& DoubleLinkedList::at(int index) {
    // TODO: 定位第 index 个结点并返回 value 引用。
    // HINT: 可以复用 node_at(index)。
    // HINT: 双向链表可从更近的一端开始遍历。
    throw std::logic_error("TODO: 实现 at (非 const)");
}

const int& DoubleLinkedList::at(int index) const {
    // TODO: 定位第 index 个结点并返回 value 常量引用。
    // HINT: const 版本应保持只读语义。
    // HINT: 可复用 const node_at(index)。
    throw std::logic_error("TODO: 实现 at (const)");
}

int DoubleLinkedList::find(int value) const noexcept {
    // TODO: 从 head_ 开始线性扫描，找到返回下标，否则返回 -1。
    // HINT: 每访问一个结点，index 递增 1。
    // HINT: 没找到时返回 -1。
    return -1;
}

void DoubleLinkedList::clear() noexcept {
    // TODO: 从头到尾释放所有结点，并恢复为空链表状态。
    // HINT: 删除当前结点前先保存 next。
    // HINT: 清空后 head_、tail_、size_ 都要复位。
}

int DoubleLinkedList::size() const noexcept {
    // TODO: 返回 size_。
    // HINT: 这是 O(1) 操作。
    // HINT: 不需要遍历链表。
    return 0;
}

bool DoubleLinkedList::empty() const noexcept {
    // TODO: 判断是否为空链表。
    // HINT: 常用判断条件是 size_ == 0。
    // HINT: 也要保证与 head_ / tail_ 状态一致。
    return false;
}

void DoubleLinkedList::print(const std::string& label) const {
    // TODO: 输出链表内容，体现双向链表相邻结点关系。
    // HINT: 遍历方向可以固定从 head_ 到 tail_。
    // HINT: 可使用 " <-> " 作为结点之间的连接符。
}

DoubleLinkedList::Node* DoubleLinkedList::node_at(int index) {
    // TODO: 检查 index，并根据 index 靠近头还是尾选择遍历方向。
    // HINT: index < size_/2 时从 head_ 走更快。
    // HINT: 否则可从 tail_ 逆向走。
    throw std::logic_error("TODO: 实现 node_at (非 const)");
}

const DoubleLinkedList::Node* DoubleLinkedList::node_at(int index) const {
    // TODO: const 版本的 node_at，思路与非 const 版本一致。
    // HINT: 返回 const Node* 保证只读。
    // HINT: 同样可以根据距离选择从头或从尾遍历。
    throw std::logic_error("TODO: 实现 node_at (const)");
}

void DoubleLinkedList::check_index(int index) const {
    // TODO: 检查 index 是否处于合法访问范围 [0, size_)。
    // HINT: 非法时抛出 std::out_of_range。
    // HINT: 负数下标也属于非法情况。
}

void DoubleLinkedList::swap(DoubleLinkedList& other) noexcept {
    // TODO: 交换 head_、tail_、size_。
    // HINT: 可使用 std::swap。
    // HINT: 该辅助函数可服务于赋值运算符实现。
}

int main() {
    // 测试用例输入数据（正常）：{1, 2, 3}，push_front(0)，push_back(4)，insert_at(2, 99)，remove_at(2)，pop_front()，pop_back()
    // 预期输出提示：链表顺序变化正确；首尾删除返回正确值；拷贝后修改副本不影响原链表。

    // 测试用例输入数据（边界）：空链表，push_back(10)，pop_back()，随后重新插入多个元素
    // 预期输出提示：单元素链表的删除能正确恢复为空链表；首尾状态维护正确。

    // 测试用例输入数据（异常）：pop_front() on empty list；at(10)；insert_at(-1, 100)
    // 预期输出提示：应抛出对应越界/非法操作异常并打印异常信息。

    return 0;
}