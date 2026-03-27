// 练习文件：循环单链表
// notes/ 章节路径：
// 1. notes/02_data_structures/02_arrays_linked_lists.md
// 2. notes/04_cs106B/04_pointer_structures.md
// 3. notes/03_cs106L/07_move_semantics_rvalue.md
// 4. notes/03_cs106L/08_raii_smart_pointers.md
// 核心知识点列表：
// - 循环链表中 tail_->next 指向头结点的结构不变量
// - 头插、尾插在循环链表中的指针维护方式
// - 单链表删除尾结点需要查找前驱
// - Rule of Five 与动态结点资源管理
// - clear 时先断环再释放，避免无限循环
// 复杂度总览表（留空让我填）：
// | 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <initializer_list>
#include <stdexcept>
#include <string>

class CircularLinkedList {
private:
    struct Node {
        int value;
        Node* next;
        Node(int v, Node* n = nullptr);
    };

public:
    CircularLinkedList();
    CircularLinkedList(std::initializer_list<int> init);
    CircularLinkedList(const CircularLinkedList& other);
    CircularLinkedList(CircularLinkedList&& other) noexcept;
    CircularLinkedList& operator=(const CircularLinkedList& other);
    CircularLinkedList& operator=(CircularLinkedList&& other) noexcept;
    ~CircularLinkedList();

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
    void print(const std::string& label = "循环链表") const;

private:
    Node* tail_;
    int size_;

    Node* node_at(int index);
    const Node* node_at(int index) const;
    void check_index(int index) const;
    void swap(CircularLinkedList& other) noexcept;
};

CircularLinkedList::Node::Node(int v, Node* n) : value(v), next(n) {
    // TODO: 初始化循环链表结点。
    // HINT: 使用成员初始化列表最直接。
    // HINT: next 表示后继结点指针。
}

CircularLinkedList::CircularLinkedList() : tail_(nullptr), size_(0) {
    // TODO: 初始化空循环链表。
    // HINT: 空链表时 tail_ 为空。
    // HINT: size_ 初始为 0。
}

CircularLinkedList::CircularLinkedList(std::initializer_list<int> init) : tail_(nullptr), size_(0) {
    // TODO: 按顺序把初始化列表元素依次尾插到循环链表中。
    // HINT: push_back 可以保持原始顺序。
    // HINT: 构造开始时对象应先处于合法空状态。
}

CircularLinkedList::CircularLinkedList(const CircularLinkedList& other) : tail_(nullptr), size_(0) {
    // TODO: 深拷贝 other 的全部结点。
    // HINT: 若 other 非空，可从 other.tail_->next 开始走一圈。
    // HINT: 每个结点都需要重新分配，不能共享指针。
}

CircularLinkedList::CircularLinkedList(CircularLinkedList&& other) noexcept : tail_(nullptr), size_(0) {
    // TODO: 以 O(1) 接管 other 的 tail_ 和 size_，并将 other 置为空。
    // HINT: 不需要逐结点复制。
    // HINT: 移动后 other.tail_ 应为 nullptr。
}

CircularLinkedList& CircularLinkedList::operator=(const CircularLinkedList& other) {
    // TODO: 处理自赋值并完成深拷贝。
    // HINT: copy-and-swap 适合这类资源管理类。
    // HINT: 关键是保证异常安全与无泄漏。
    throw std::logic_error("TODO: 实现循环链表拷贝赋值");
}

CircularLinkedList& CircularLinkedList::operator=(CircularLinkedList&& other) noexcept {
    // TODO: 处理自移动；释放旧资源；接管 other 资源并将 other 置空。
    // HINT: clear() 可先清理当前对象。
    // HINT: 接管后别忘记同步 size_。
    throw std::logic_error("TODO: 实现循环链表移动赋值");
}

CircularLinkedList::~CircularLinkedList() {
    // TODO: 释放所有结点。
    // HINT: 可复用 clear()。
    // HINT: 循环结构释放前要避免无限遍历。
}

void CircularLinkedList::push_front(int value) {
    // TODO: 在头部插入新结点，并维护 tail_->next 指向新头结点。
    // HINT: 空链表时新结点应指向自己形成闭环。
    // HINT: 非空时 tail_ 不一定变化。
}

void CircularLinkedList::push_back(int value) {
    // TODO: 在尾部插入新结点。
    // HINT: 可以先按头插接入，再移动 tail_。
    // HINT: 保持 tail_->next 仍然指向头结点。
}

int CircularLinkedList::pop_front() {
    // TODO: 删除头结点并返回其值。
    // HINT: 空链表时应抛出异常。
    // HINT: 单元素时删除后 tail_ 应置空。
    throw std::logic_error("TODO: 实现 pop_front");
}

int CircularLinkedList::pop_back() {
    // TODO: 删除尾结点并返回其值。
    // HINT: 单链表删除尾结点时，需要先找到尾结点前驱。
    // HINT: 单元素场景可复用 pop_front。
    throw std::logic_error("TODO: 实现 pop_back");
}

void CircularLinkedList::insert_at(int index, int value) {
    // TODO: 检查 index；处理头尾特例；中间插入时定位前驱并接入新结点。
    // HINT: 允许 index == size_ 表示尾插。
    // HINT: 中间插入只需要修改前驱的 next 与新结点的 next。
}

int CircularLinkedList::remove_at(int index) {
    // TODO: 检查 index；处理头尾特例；定位前驱后删除目标结点。
    // HINT: index == 0 和 index == size_-1 可分别复用头删与尾删。
    // HINT: 删除中间结点时只需跳过目标结点。
    throw std::logic_error("TODO: 实现 remove_at");
}

int& CircularLinkedList::at(int index) {
    // TODO: 定位第 index 个结点并返回 value 引用。
    // HINT: 可复用 node_at(index)。
    // HINT: 访问前先保证下标合法。
    throw std::logic_error("TODO: 实现 at (非 const)");
}

const int& CircularLinkedList::at(int index) const {
    // TODO: 定位第 index 个结点并返回 value 常量引用。
    // HINT: const 版本应保持只读语义。
    // HINT: 可复用 const node_at(index)。
    throw std::logic_error("TODO: 实现 at (const)");
}

int CircularLinkedList::find(int value) const noexcept {
    // TODO: 从头结点开始线性扫描一圈，找到返回下标，否则返回 -1。
    // HINT: 空链表可直接返回 -1。
    // HINT: 用 size_ 控制遍历次数，避免在环上无限循环。
    return -1;
}

void CircularLinkedList::clear() noexcept {
    // TODO: 释放所有结点并恢复为空链表状态。
    // HINT: 可先打破环，再按普通单链表删除。
    // HINT: 清空后 tail_ 和 size_ 都要复位。
}

int CircularLinkedList::size() const noexcept {
    // TODO: 返回 size_。
    // HINT: 这是 O(1) 操作。
    // HINT: 无需遍历链表。
    return 0;
}

bool CircularLinkedList::empty() const noexcept {
    // TODO: 判断是否为空链表。
    // HINT: 常用条件是 size_ == 0。
    // HINT: 也要与 tail_ 状态保持一致。
    return false;
}

void CircularLinkedList::print(const std::string& label) const {
    // TODO: 输出循环链表内容，并体现最后会回到头结点。
    // HINT: 空链表时可输出 (empty)。
    // HINT: 非空时从 tail_->next 出发遍历 size_ 个结点。
}

CircularLinkedList::Node* CircularLinkedList::node_at(int index) {
    // TODO: 检查下标合法后，从头结点出发走到目标位置。
    // HINT: 头结点是 tail_->next。
    // HINT: 用 for 循环前进 index 步。
    throw std::logic_error("TODO: 实现 node_at (非 const)");
}

const CircularLinkedList::Node* CircularLinkedList::node_at(int index) const {
    // TODO: const 版本的 node_at，思路与非 const 版本一致。
    // HINT: 返回 const Node* 保证只读。
    // HINT: 同样从 tail_->next 出发。
    throw std::logic_error("TODO: 实现 node_at (const)");
}

void CircularLinkedList::check_index(int index) const {
    // TODO: 检查 index 是否处于合法访问范围 [0, size_)。
    // HINT: 非法时抛出 std::out_of_range。
    // HINT: 负数下标也属于非法情况。
}

void CircularLinkedList::swap(CircularLinkedList& other) noexcept {
    // TODO: 交换 tail_ 与 size_。
    // HINT: 可使用 std::swap。
    // HINT: 该辅助函数可服务于赋值运算符实现。
}

int main() {
    // 测试用例输入数据（正常）：{1, 2, 3}，push_front(0)，push_back(4)，insert_at(2, 99)，remove_at(2)，pop_back()
    // 预期输出提示：循环链表顺序变化正确；头尾插删后环结构仍合法；拷贝后修改副本不影响原链表。

    // 测试用例输入数据（边界）：空链表，push_back(10)，pop_front()，随后重新插入多个元素
    // 预期输出提示：单元素循环链表删除后能恢复为空；tail_->next 始终正确表示头结点。

    // 测试用例输入数据（异常）：pop_front() on empty list；at(5)；insert_at(-1, 100)
    // 预期输出提示：应抛出对应越界/非法操作异常并打印异常信息。

    return 0;
}