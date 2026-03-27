// 练习文件：开放寻址法哈希表（线性探测）
// notes/ 章节路径：
// 1. notes/02_data_structures/07_hash_tables.md
// 2. notes/02_data_structures/01_complexity_analysis.md
// 3. notes/03_cs106L/03_stl_containers.md
// 4. notes/03_cs106L/07_move_semantics_rvalue.md
// 5. notes/03_cs106L/08_raii_smart_pointers.md
// 核心知识点列表：
// - 开放寻址法与线性探测
// - EMPTY / ACTIVE / DELETED 三种槽位状态
// - 负载因子与 rehash 扩容
// - 墓碑标记对查找链的影响
// - Rule of Five 与动态数组资源管理
// 复杂度总览表（留空让我填）：
// | 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <functional>
#include <initializer_list>
#include <sstream>
#include <stdexcept>
#include <string>

class HashTableOpenAddressing {
public:
    explicit HashTableOpenAddressing(int capacity = 8);
    HashTableOpenAddressing(std::initializer_list<int> init);
    HashTableOpenAddressing(const HashTableOpenAddressing& other);
    HashTableOpenAddressing(HashTableOpenAddressing&& other) noexcept;
    HashTableOpenAddressing& operator=(const HashTableOpenAddressing& other);
    HashTableOpenAddressing& operator=(HashTableOpenAddressing&& other) noexcept;
    ~HashTableOpenAddressing();

    bool insert(int value);
    bool contains(int value) const;
    bool remove(int value);
    void clear() noexcept;
    int size() const noexcept;
    bool empty() const noexcept;
    int capacity() const noexcept;
    double load_factor() const noexcept;
    void rehash(int new_capacity);
    std::string to_string() const;
    void print_table(const std::string& label = "开放寻址哈希表") const;

private:
    enum class SlotState { EMPTY, ACTIVE, DELETED };

    struct Entry {
        int value;
        SlotState state;
        Entry();
    };

    Entry* entries_;
    int capacity_;
    int size_;
    int occupied_count_;

    static int index_for_value(int value, int capacity) noexcept;
    int find_slot_for_insert(int value) const;
    void swap(HashTableOpenAddressing& other) noexcept;
};

HashTableOpenAddressing::Entry::Entry() : value(0), state(SlotState::EMPTY) {
    // TODO: 初始化槽位默认值与状态。
    // HINT: value 可设为 0，关键是 state 应为 EMPTY。
    // HINT: 这样 new Entry[n] 后所有槽位都处于空状态。
}

HashTableOpenAddressing::HashTableOpenAddressing(int capacity)
    : entries_(nullptr), capacity_(capacity > 0 ? capacity : 8), size_(0), occupied_count_(0) {
    // TODO: 分配 capacity_ 个槽位。
    // HINT: 使用动态数组保存 Entry。
    // HINT: 非法容量可回退到默认值。
}

HashTableOpenAddressing::HashTableOpenAddressing(std::initializer_list<int> init)
    : entries_(nullptr), capacity_(8), size_(0), occupied_count_(0) {
    // TODO: 先构造空表，再依次插入初始化列表元素。
    // HINT: 复用 insert，统一处理冲突和扩容。
    // HINT: 不要手写重复逻辑。
}

HashTableOpenAddressing::HashTableOpenAddressing(const HashTableOpenAddressing& other)
    : entries_(nullptr), capacity_(0), size_(0), occupied_count_(0) {
    // TODO: 深拷贝槽位数组与元数据。
    // HINT: 开放寻址无需重建链表，逐槽位复制即可。
    // HINT: 注意 capacity_、size_、occupied_count_ 的同步。
}

HashTableOpenAddressing::HashTableOpenAddressing(HashTableOpenAddressing&& other) noexcept
    : entries_(nullptr), capacity_(0), size_(0), occupied_count_(0) {
    // TODO: O(1) 接管 other 的动态数组。
    // HINT: 接管后将 other 置为空状态。
    // HINT: 不需要逐槽位复制。
}

HashTableOpenAddressing& HashTableOpenAddressing::operator=(const HashTableOpenAddressing& other) {
    // TODO: 完成拷贝赋值。
    // HINT: 优先考虑 copy-and-swap。
    // HINT: 注意自赋值和异常安全。
    throw std::logic_error("TODO: 实现 HashTableOpenAddressing 拷贝赋值");
}

HashTableOpenAddressing& HashTableOpenAddressing::operator=(HashTableOpenAddressing&& other) noexcept {
    // TODO: 完成移动赋值。
    // HINT: 先释放旧数组，再接管新数组。
    // HINT: 别忘了把 other 清空。
    throw std::logic_error("TODO: 实现 HashTableOpenAddressing 移动赋值");
}

HashTableOpenAddressing::~HashTableOpenAddressing() {
    // TODO: 释放槽位数组。
    // HINT: 直接 delete[] entries_ 即可。
    // HINT: Entry 内部没有额外动态资源。
}

bool HashTableOpenAddressing::insert(int value) {
    // TODO: 检查重复、必要时扩容，并通过线性探测插入。
    // HINT: 注意优先复用第一个 DELETED 槽位。
    // HINT: 开放寻址的负载因子不宜过高。
    throw std::logic_error("TODO: 实现 HashTableOpenAddressing::insert");
}

bool HashTableOpenAddressing::contains(int value) const {
    // TODO: 按线性探测规则查找 value。
    // HINT: 遇到 EMPTY 才能确认不存在。
    // HINT: 遇到 DELETED 不能提前停止。
    throw std::logic_error("TODO: 实现 HashTableOpenAddressing::contains");
}

bool HashTableOpenAddressing::remove(int value) {
    // TODO: 找到目标值后将槽位标记为 DELETED。
    // HINT: 不要直接改成 EMPTY，否则会破坏查找链。
    // HINT: 删除成功后 size_ 要减少。
    throw std::logic_error("TODO: 实现 HashTableOpenAddressing::remove");
}

void HashTableOpenAddressing::clear() noexcept {
    // TODO: 将所有槽位重置为 EMPTY。
    // HINT: 保留 capacity_，便于后续复用。
    // HINT: occupied_count_ 与 size_ 都要重置。
}

int HashTableOpenAddressing::size() const noexcept {
    // TODO: 返回 size_。
    // HINT: O(1) 直接返回。
    // HINT: 无需扫描数组。
    return 0;
}

bool HashTableOpenAddressing::empty() const noexcept {
    // TODO: 判断是否为空。
    // HINT: 常见条件是 size_ == 0。
    // HINT: 应与逻辑元素数量保持一致。
    return false;
}

int HashTableOpenAddressing::capacity() const noexcept {
    // TODO: 返回 capacity_。
    // HINT: O(1) 返回即可。
    // HINT: 容量是槽位总数，不是元素个数。
    return 0;
}

double HashTableOpenAddressing::load_factor() const noexcept {
    // TODO: 返回 size_ / capacity_。
    // HINT: 注意 capacity_ 为 0 的保护。
    // HINT: 记得使用浮点除法。
    return 0.0;
}

void HashTableOpenAddressing::rehash(int new_capacity) {
    // TODO: 重建更大的表，并重新插入所有 ACTIVE 元素。
    // HINT: 不能直接 memcpy，因为容量变化会改变位置。
    // HINT: new_capacity 非法时应抛异常。
    throw std::logic_error("TODO: 实现 HashTableOpenAddressing::rehash");
}

std::string HashTableOpenAddressing::to_string() const {
    // TODO: 输出每个槽位的状态或值。
    // HINT: 可打印 EMPTY / DELETED / 具体数值。
    // HINT: 用于观察线性探测效果会很直观。
    throw std::logic_error("TODO: 实现 HashTableOpenAddressing::to_string");
}

void HashTableOpenAddressing::print_table(const std::string& label) const {
    // TODO: 输出 size、capacity、load_factor 与槽位内容。
    // HINT: 复用 to_string() 可减少重复代码。
    // HINT: 标签参数便于区分不同测试阶段。
}

int HashTableOpenAddressing::index_for_value(int value, int capacity) noexcept {
    // TODO: 结合 std::hash<int> 计算起始槽位。
    // HINT: 取模结果应落在 [0, capacity) 内。
    // HINT: capacity 应保证为正。
    return 0;
}

int HashTableOpenAddressing::find_slot_for_insert(int value) const {
    // TODO: 线性探测寻找可插入槽位。
    // HINT: 记录第一个 DELETED 槽位，优先回收墓碑。
    // HINT: 若发现同值 ACTIVE 槽位，可直接返回该位置。
    throw std::logic_error("TODO: 实现 HashTableOpenAddressing::find_slot_for_insert");
}

void HashTableOpenAddressing::swap(HashTableOpenAddressing& other) noexcept {
    // TODO: 交换 entries_、capacity_、size_、occupied_count_。
    // HINT: 可使用 std::swap。
    // HINT: 该函数常用于 copy-and-swap。
}

int main() {
    // 测试用例输入数据（正常）：{10,18,26,34,3}，contains(26)，insert(42)，remove(18)
    // 预期输出提示：发生冲突的元素应按线性探测落在后续槽位；删除后槽位应保留墓碑；拷贝后修改副本不影响原表。

    // 测试用例输入数据（边界）：空表，insert(7)，重复 insert(7)，remove(100)，clear() 后重新插入
    // 预期输出提示：重复值按设定策略处理；删除不存在元素返回失败；clear 后仍可继续使用。

    // 测试用例输入数据（异常）：rehash(0)
    // 预期输出提示：应抛出非法容量相关异常并打印异常信息。

    return 0;
}