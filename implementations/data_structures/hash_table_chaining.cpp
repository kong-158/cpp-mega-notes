// 练习文件：链地址法哈希表
// notes/ 章节路径：
// 1. notes/02_data_structures/07_hash_tables.md
// 2. notes/02_data_structures/01_complexity_analysis.md
// 3. notes/03_cs106L/03_stl_containers.md
// 4. notes/03_cs106L/07_move_semantics_rvalue.md
// 5. notes/03_cs106L/08_raii_smart_pointers.md
// 核心知识点列表：
// - 哈希函数与桶下标映射
// - 链地址法解决冲突
// - 负载因子与 rehash 扩容
// - 单链表头插、查找、删除
// - Rule of Five 与桶数组资源管理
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

class HashTableChaining {
public:
    explicit HashTableChaining(int bucket_count = 8);
    HashTableChaining(std::initializer_list<int> init);
    HashTableChaining(const HashTableChaining& other);
    HashTableChaining(HashTableChaining&& other) noexcept;
    HashTableChaining& operator=(const HashTableChaining& other);
    HashTableChaining& operator=(HashTableChaining&& other) noexcept;
    ~HashTableChaining();

    bool insert(int value);
    bool contains(int value) const;
    bool remove(int value);
    void clear() noexcept;
    int size() const noexcept;
    bool empty() const noexcept;
    int bucket_count() const noexcept;
    double load_factor() const noexcept;
    void rehash(int new_bucket_count);
    std::string to_string() const;
    void print_table(const std::string& label = "链地址哈希表") const;

private:
    struct Node {
        int value;
        Node* next;
        explicit Node(int v);
    };

    Node** buckets_;
    int bucket_count_;
    int size_;

    void release_all() noexcept;
    int bucket_index(int value) const noexcept;
    static int index_for_value(int value, int bucket_count) noexcept;
    void swap(HashTableChaining& other) noexcept;
};

HashTableChaining::Node::Node(int v) : value(v), next(nullptr) {
    // TODO: 初始化链表结点。
    // HINT: 保存值并将 next 设为空。
    // HINT: 这是桶内链表的基础结点。
}

HashTableChaining::HashTableChaining(int bucket_count)
    : buckets_(nullptr), bucket_count_(bucket_count > 0 ? bucket_count : 8), size_(0) {
    // TODO: 分配 bucket_count_ 个空桶。
    // HINT: buckets_ 是 Node* 数组，初始都应为 nullptr。
    // HINT: 若传入桶数非法，可回退到默认值。
}

HashTableChaining::HashTableChaining(std::initializer_list<int> init)
    : buckets_(nullptr), bucket_count_(8), size_(0) {
    // TODO: 先初始化空表，再依次插入初始化列表元素。
    // HINT: 可复用公有 insert。
    // HINT: 插入时自动处理冲突与扩容。
}

HashTableChaining::HashTableChaining(const HashTableChaining& other)
    : buckets_(nullptr), bucket_count_(0), size_(0) {
    // TODO: 深拷贝所有桶和链表结点。
    // HINT: 每个桶都要独立复制，不可共享结点。
    // HINT: 可逐桶遍历并尾插复制链表。
}

HashTableChaining::HashTableChaining(HashTableChaining&& other) noexcept
    : buckets_(nullptr), bucket_count_(0), size_(0) {
    // TODO: 以 O(1) 接管 other 的桶数组与元数据。
    // HINT: 接管后将 other 置为空状态。
    // HINT: 不需要重新分配或重建链表。
}

HashTableChaining& HashTableChaining::operator=(const HashTableChaining& other) {
    // TODO: 完成拷贝赋值。
    // HINT: 优先考虑 copy-and-swap。
    // HINT: 注意自赋值与异常安全。
    throw std::logic_error("TODO: 实现 HashTableChaining 拷贝赋值");
}

HashTableChaining& HashTableChaining::operator=(HashTableChaining&& other) noexcept {
    // TODO: 完成移动赋值。
    // HINT: 先释放旧资源，再接管新资源。
    // HINT: 别忘了把 other 置为空状态。
    throw std::logic_error("TODO: 实现 HashTableChaining 移动赋值");
}

HashTableChaining::~HashTableChaining() {
    // TODO: 释放所有链表结点和桶数组。
    // HINT: 可先 release_all()，再 delete[] buckets_。
    // HINT: 注意 nullptr 删除安全。
}

bool HashTableChaining::insert(int value) {
    // TODO: 若不存在则插入 value，必要时先 rehash。
    // HINT: 可先 contains 检查重复值。
    // HINT: 头插法实现最简单。
    throw std::logic_error("TODO: 实现 HashTableChaining::insert");
}

bool HashTableChaining::contains(int value) const {
    // TODO: 在目标桶的链表中查找 value。
    // HINT: 先根据 bucket_index 定位桶。
    // HINT: 逐结点比较即可。
    throw std::logic_error("TODO: 实现 HashTableChaining::contains");
}

bool HashTableChaining::remove(int value) {
    // TODO: 在目标桶链表中删除 value。
    // HINT: 需要同时维护 current 和 previous。
    // HINT: 注意删除头结点的特殊情况。
    throw std::logic_error("TODO: 实现 HashTableChaining::remove");
}

void HashTableChaining::clear() noexcept {
    // TODO: 清空所有桶中的链表结点。
    // HINT: 可复用 release_all()。
    // HINT: 清空后别忘了 size_ 归零，桶指针重新置空。
}

int HashTableChaining::size() const noexcept {
    // TODO: 返回 size_。
    // HINT: O(1) 直接返回。
    // HINT: 无需遍历。
    return 0;
}

bool HashTableChaining::empty() const noexcept {
    // TODO: 判断哈希表是否为空。
    // HINT: 常见条件是 size_ == 0。
    // HINT: 应与桶中元素状态一致。
    return false;
}

int HashTableChaining::bucket_count() const noexcept {
    // TODO: 返回当前桶数。
    // HINT: O(1) 返回 bucket_count_。
    // HINT: 这是负载因子计算的基础。
    return 0;
}

double HashTableChaining::load_factor() const noexcept {
    // TODO: 返回 size_ / bucket_count_。
    // HINT: 注意除数为 0 时的保护。
    // HINT: 记得做浮点除法。
    return 0.0;
}

void HashTableChaining::rehash(int new_bucket_count) {
    // TODO: 重新分配更合适的桶数组并搬运所有元素。
    // HINT: 可直接移动旧结点到新桶，避免重复 new/delete。
    // HINT: 新桶数非法时可抛出异常。
    throw std::logic_error("TODO: 实现 HashTableChaining::rehash");
}

std::string HashTableChaining::to_string() const {
    // TODO: 输出每个桶中的链表内容。
    // HINT: 可按 bucket[i]: a -> b 的形式组织。
    // HINT: 空桶可打印 (empty)。
    throw std::logic_error("TODO: 实现 HashTableChaining::to_string");
}

void HashTableChaining::print_table(const std::string& label) const {
    // TODO: 输出表的概览信息和桶内容。
    // HINT: 可打印 size、bucket_count、load_factor。
    // HINT: 复用 to_string() 更省事。
}

void HashTableChaining::release_all() noexcept {
    // TODO: 释放所有桶中链表结点，但不删除桶数组本身。
    // HINT: 逐桶遍历，单链表逐结点 delete。
    // HINT: 释放后将各桶头指针设为 nullptr。
}

int HashTableChaining::bucket_index(int value) const noexcept {
    // TODO: 根据当前 bucket_count_ 计算 value 的桶下标。
    // HINT: 可复用 index_for_value。
    // HINT: 注意哈希值到下标的映射范围。
    return 0;
}

int HashTableChaining::index_for_value(int value, int bucket_count) noexcept {
    // TODO: 结合 std::hash<int> 计算桶下标。
    // HINT: 取模范围应为 [0, bucket_count)。
    // HINT: 注意 bucket_count 必须有效。
    return 0;
}

void HashTableChaining::swap(HashTableChaining& other) noexcept {
    // TODO: 交换 buckets_、bucket_count_、size_。
    // HINT: 可使用 std::swap。
    // HINT: 常用于 copy-and-swap。
}

int main() {
    // 测试用例输入数据（正常）：{1,9,17,2,10,18}，contains(10)，insert(26)，remove(9)
    // 预期输出提示：冲突元素应进入同一桶链表；删除后链表仍正确连接；拷贝后修改副本不影响原表。

    // 测试用例输入数据（边界）：空表，insert(42)，重复 insert(42)，remove(100)，clear() 后重新插入
    // 预期输出提示：重复值按设定策略处理；删除不存在元素返回失败；clear 后仍可继续使用。

    // 测试用例输入数据（异常）：rehash(0)
    // 预期输出提示：应抛出非法桶数相关异常并打印异常信息。

    return 0;
}