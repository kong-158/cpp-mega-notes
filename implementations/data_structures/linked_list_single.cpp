// 练习文件：单链表
// notes/ 章节路径：
// 1. notes/02_data_structures/02_arrays_linked_lists.md
// 2. notes/04_cs106B/04_pointer_structures.md
// 3. notes/03_cs106L/07_move_semantics_rvalue.md
// 4. notes/03_cs106L/08_raii_smart_pointers.md
// 核心知识点列表：
// - 单链表结点结构与指针连接
// - 头插、尾插与中间插入删除
// - 深拷贝与资源释放
// - 维护 head / tail / size 三个关键状态
// - 线性访问与边界检查
// 复杂度总览表（留空让我填）：
// | 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <initializer_list>
#include <stdexcept>
#include <string>

class SingleLinkedList {
private:
    struct Node {
        int value;
        Node* next;
        Node(int v, Node* n = nullptr);
    };

public:
    SingleLinkedList();
    SingleLinkedList(std::initializer_list<int> init);
    SingleLinkedList(const SingleLinkedList& other);
    SingleLinkedList(SingleLinkedList&& other) noexcept;
    SingleLinkedList& operator=(const SingleLinkedList& other);
    SingleLinkedList& operator=(SingleLinkedList&& other) noexcept;
    ~SingleLinkedList();

    void push_front(int value);
    void push_back(int value);
    void insert_at(int index, int value);
    int remove_at(int index);
    int& at(int index);
    const int& at(int index) const;
    int find(int value) const noexcept;
    void clear() noexcept;
    int size() const noexcept;
    bool empty() const noexcept;
    void print(const std::string& label = "单链表") const;

private:
    Node* head_;
    Node* tail_;
    int size_;

    Node* node_at(int index);
    const Node* node_at(int index) const;
    void check_index(int index) const;
    void swap(SingleLinkedList& other) noexcept;
};

SingleLinkedList::Node::Node(int v, Node* n) : value(v), next(n) {
    // TODO: 初始化结点的值和 next 指针。
    // HINT: 结点构造通常只负责成员初始化。
    // HINT: 可以使用成员初始化列表。
}

SingleLinkedList::SingleLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {
    // TODO: 初始化为空链表。
    // HINT: 空链表的 head_ 和 tail_ 都应为 nullptr。
    // HINT: size_ 应从 0 开始。
}

SingleLinkedList::SingleLinkedList(std::initializer_list<int> init) : head_(nullptr), tail_(nullptr), size_(0) {
    // TODO: 遍历初始化列表，按顺序插入元素。
    // HINT: 若想保持顺序，通常选择 push_back。
    // HINT: 注意初始化前对象需处于合法空状态。
}

SingleLinkedList::SingleLinkedList(const SingleLinkedList& other) : head_(nullptr), tail_(nullptr), size_(0) {
    // TODO: 深拷贝 other 的全部结点。
    // HINT: 不要直接复制头指针，否则会导致共享链表。
    // HINT: 可以从 other.head_ 开始顺序遍历。
}

SingleLinkedList::SingleLinkedList(SingleLinkedList&& other) noexcept : head_(nullptr), tail_(nullptr), size_(0) {
    // TODO: 接管 other 的头尾指针和大小信息，并清空 other。
    // HINT: 移动后 other 仍需可安全析构。
    // HINT: 这一步通常是 O(1)。
}

SingleLinkedList& SingleLinkedList::operator=(const SingleLinkedList& other) {
    // TODO: 处理自赋值并完成深拷贝。
    // HINT: 可以使用 copy-and-swap 简化资源管理。
    // HINT: 先复制成功再替换旧资源更安全。
    throw std::logic_error("TODO: 实现单链表拷贝赋值");
}

SingleLinkedList& SingleLinkedList::operator=(SingleLinkedList&& other) noexcept {
    // TODO: 处理自移动；释放当前链表；接管 other 资源。
    // HINT: 可以先 clear()，再转移 head_/tail_/size_。
    // HINT: 完成后记得把 other 置空。
    throw std::logic_error("TODO: 实现单链表移动赋值");
}

SingleLinkedList::~SingleLinkedList() {
    // TODO: 释放链表全部结点。
    // HINT: clear() 可以复用析构逻辑。
    // HINT: 删除前先保存 next 指针。
}

void SingleLinkedList::push_front(int value) {
    // TODO: 创建新结点插到头部，并正确维护 head_ / tail_ / size_。
    // HINT: 新结点的 next 应指向旧 head_。
    // HINT: 空链表头插时 tail_ 也要更新。
}

void SingleLinkedList::push_back(int value) {
    // TODO: 在尾部插入新结点，并正确维护 tail_。
    // HINT: 若维护了 tail_，尾插可以做到 O(1)。
    // HINT: 空链表尾插时 head_ 和 tail_ 都需要赋值。
}

void SingleLinkedList::insert_at(int index, int value) {
    // TODO: 检查 index；处理头插/尾插特例；定位前驱后完成中间插入。
    // HINT: 单链表中间插入通常需要先找到 index-1 位置结点。
    // HINT: 允许 index == size_ 表示在末尾插入。
}

int SingleLinkedList::remove_at(int index) {
    // TODO: 检查 index；区分删除头结点与普通结点；维护 tail_ 与 size_。
    // HINT: 删除头结点时不需要找前驱。
    // HINT: 删除最后一个结点后要考虑链表变空的情况。
    throw std::logic_error("TODO: 实现 remove_at");
}

int& SingleLinkedList::at(int index) {
    // TODO: 定位到第 index 个结点并返回其 value 引用。
    // HINT: 可以复用 node_at(index)。
    // HINT: 返回引用后可直接修改链表元素。
    throw std::logic_error("TODO: 实现 at (非 const)");
}

const int& SingleLinkedList::at(int index) const {
    // TODO: 定位到第 index 个结点并返回其 value 常量引用。
    // HINT: const 版本可复用 const node_at。
    // HINT: 注意返回类型是 const int&。
    throw std::logic_error("TODO: 实现 at (const)");
}

int SingleLinkedList::find(int value) const noexcept {
    // TODO: 从 head_ 开始线性查找目标值；找到返回下标，否则返回 -1。
    // HINT: 可以维护一个 index 计数器。
    // HINT: 遍历结束条件是 current == nullptr。
    return -1;
}

void SingleLinkedList::clear() noexcept {
    // TODO: 逐结点释放链表，并把 head_ / tail_ / size_ 复位。
    // HINT: 先存 next 再 delete 当前结点。
    // HINT: 清空后对象应恢复为空链表状态。
}

int SingleLinkedList::size() const noexcept {
    // TODO: 返回 size_。
    // HINT: 这是 O(1) 操作。
    // HINT: 不需要遍历链表。
    return 0;
}

bool SingleLinkedList::empty() const noexcept {
    // TODO: 判断链表是否为空。
    // HINT: 常见写法是 return size_ == 0。
    // HINT: 也可以基于 head_ 判断，但要与 size_ 保持一致。
    return false;
}

void SingleLinkedList::print(const std::string& label) const {
    // TODO: 从头到尾输出链表内容。
    // HINT: 可以使用 current 指针逐步后移。
    // HINT: 注意最后一个元素后不要多输出箭头。
}

SingleLinkedList::Node* SingleLinkedList::node_at(int index) {
    // TODO: 检查 index；从 head_ 出发走到第 index 个结点并返回。
    // HINT: 这是很多操作的通用辅助函数。
    // HINT: for 循环次数通常与 index 成正比。
    throw std::logic_error("TODO: 实现 node_at (非 const)");
}

const SingleLinkedList::Node* SingleLinkedList::node_at(int index) const {
    // TODO: const 版本的 node_at，逻辑与非 const 版本类似。
    // HINT: 可与非 const 版本保持遍历思路一致。
    // HINT: 返回 const Node* 以保证只读语义。
    throw std::logic_error("TODO: 实现 node_at (const)");
}

void SingleLinkedList::check_index(int index) const {
    // TODO: 检查 index 是否落在 [0, size_) 范围内。
    // HINT: 下标越界时建议抛出 std::out_of_range。
    // HINT: 别忘了处理负数下标。
}

void SingleLinkedList::swap(SingleLinkedList& other) noexcept {
    // TODO: 交换两个链表对象的内部指针和 size_。
    // HINT: 需要交换 head_、tail_、size_。
    // HINT: 这是实现赋值运算符的常用辅助函数。
}

int main() {
    // 测试用例输入数据（正常）：{1, 2, 3}，push_front(0)，push_back(4)，insert_at(2, 99)，remove_at(3)
    // 预期输出提示：链表顺序正确变化；find(99) 返回正确位置；拷贝后修改副本不影响原链表。

    // 测试用例输入数据（边界）：空链表，push_back(10)，remove_at(0)，再次插入多个元素
    // 预期输出提示：空链表到单元素链表转换正确；删除唯一元素后链表恢复为空。

    // 测试用例输入数据（异常）：remove_at(0) on empty list；at(10)；insert_at(5, 100)
    // 预期输出提示：应抛出越界异常并打印异常说明。

    return 0;
}