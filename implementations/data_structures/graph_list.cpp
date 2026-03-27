// 练习文件：邻接表图
// notes/ 章节路径：
// 1. notes/02_data_structures/08_graphs.md
// 2. notes/04_cs106B/05_graph_theory.md
// 3. notes/02_data_structures/01_complexity_analysis.md
// 4. notes/03_cs106L/07_move_semantics_rvalue.md
// 5. notes/03_cs106L/08_raii_smart_pointers.md
// 核心知识点列表：
// - 邻接表的链式存储方式
// - 有向图与无向图的边更新差异
// - 删除边时的单链表操作
// - BFS 在邻接表上的实现
// - Rule of Five 与表头数组/结点资源管理
// 复杂度总览表（留空让我填）：
// | 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class GraphList {
public:
    explicit GraphList(int vertex_count = 0, bool directed = false);
    GraphList(const GraphList& other);
    GraphList(GraphList&& other) noexcept;
    GraphList& operator=(const GraphList& other);
    GraphList& operator=(GraphList&& other) noexcept;
    ~GraphList();

    bool add_edge(int from, int to, int weight = 1);
    bool remove_edge(int from, int to);
    bool has_edge(int from, int to) const;
    int edge_weight(int from, int to) const;
    std::vector<int> neighbors(int vertex) const;
    std::vector<int> bfs(int start) const;
    void clear() noexcept;
    int vertex_count() const noexcept;
    int edge_count() const noexcept;
    bool empty() const noexcept;
    bool directed() const noexcept;
    std::string to_string() const;
    void print_graph(const std::string& label = "邻接表图") const;

private:
    struct EdgeNode {
        int to;
        int weight;
        EdgeNode* next;
        EdgeNode(int to_vertex, int edge_weight, EdgeNode* next_node = nullptr);
    };

    EdgeNode** heads_;
    int vertex_count_;
    int edge_count_;
    bool directed_;

    void allocate_heads(int vertex_count);
    void release_all() noexcept;
    bool remove_directed_edge(int from, int to) noexcept;
    void validate_vertex(int vertex) const;
    void swap(GraphList& other) noexcept;
};

GraphList::EdgeNode::EdgeNode(int to_vertex, int edge_weight, EdgeNode* next_node)
    : to(to_vertex), weight(edge_weight), next(next_node) {
    // TODO: 初始化邻接表结点。
    // HINT: 保存终点、边权以及 next 指针。
    // HINT: 头插法时 next_node 就是旧表头。
}

GraphList::GraphList(int vertex_count, bool directed)
    : heads_(nullptr), vertex_count_(vertex_count), edge_count_(0), directed_(directed) {
    // TODO: 校验顶点数并分配表头数组。
    // HINT: heads_ 是 EdgeNode* 数组，初始都应为 nullptr。
    // HINT: 顶点数为 0 时允许得到空图。
}

GraphList::GraphList(const GraphList& other)
    : heads_(nullptr), vertex_count_(0), edge_count_(0), directed_(false) {
    // TODO: 深拷贝所有邻接链表。
    // HINT: 每个顶点的链表都要独立复制，不能共享结点。
    // HINT: 可用尾插保持原顺序。
}

GraphList::GraphList(GraphList&& other) noexcept
    : heads_(nullptr), vertex_count_(0), edge_count_(0), directed_(false) {
    // TODO: O(1) 接管表头数组资源。
    // HINT: 接管后将 other 置为空状态。
    // HINT: 不需要逐结点复制。
}

GraphList& GraphList::operator=(const GraphList& other) {
    // TODO: 完成拷贝赋值。
    // HINT: 优先考虑 copy-and-swap。
    // HINT: 注意自赋值与异常安全。
    throw std::logic_error("TODO: 实现 GraphList 拷贝赋值");
}

GraphList& GraphList::operator=(GraphList&& other) noexcept {
    // TODO: 完成移动赋值。
    // HINT: 先释放旧链表，再接管新资源。
    // HINT: 别忘了把 other 清空。
    throw std::logic_error("TODO: 实现 GraphList 移动赋值");
}

GraphList::~GraphList() {
    // TODO: 释放所有邻接表结点和表头数组。
    // HINT: 可先 release_all()，再 delete[] heads_。
    // HINT: 注意 nullptr 删除安全。
}

bool GraphList::add_edge(int from, int to, int weight) {
    // TODO: 若不存在则插入边，必要时同时插入反向边。
    // HINT: 插入前先判断是否已存在重边。
    // HINT: 头插法实现最简单。
    throw std::logic_error("TODO: 实现 GraphList::add_edge");
}

bool GraphList::remove_edge(int from, int to) {
    // TODO: 删除目标边；无向图还要删除对称边。
    // HINT: 可封装 remove_directed_edge 处理单向删除。
    // HINT: 只有逻辑边真正存在时才减少 edge_count_。
    throw std::logic_error("TODO: 实现 GraphList::remove_edge");
}

bool GraphList::has_edge(int from, int to) const {
    // TODO: 在 from 的邻接链表中查找 to。
    // HINT: 先校验顶点合法。
    // HINT: 单链表逐结点比较即可。
    throw std::logic_error("TODO: 实现 GraphList::has_edge");
}

int GraphList::edge_weight(int from, int to) const {
    // TODO: 返回目标边的权值，不存在时抛异常。
    // HINT: 遍历 from 的邻接链表。
    // HINT: 找到后直接返回结点中的 weight。
    throw std::logic_error("TODO: 实现 GraphList::edge_weight");
}

std::vector<int> GraphList::neighbors(int vertex) const {
    // TODO: 收集指定顶点的所有邻接点。
    // HINT: 遍历对应链表即可。
    // HINT: 注意先检查 vertex 是否越界。
    throw std::logic_error("TODO: 实现 GraphList::neighbors");
}

std::vector<int> GraphList::bfs(int start) const {
    // TODO: 使用队列执行 BFS。
    // HINT: 邻接表 BFS 只遍历真实存在的边。
    // HINT: 需要 visited 数组防止重复访问。
    throw std::logic_error("TODO: 实现 GraphList::bfs");
}

void GraphList::clear() noexcept {
    // TODO: 释放所有邻接边结点，并把表头重置为空。
    // HINT: clear 后仍保留顶点数不变。
    // HINT: edge_count_ 要归零。
}

int GraphList::vertex_count() const noexcept {
    // TODO: 返回 vertex_count_。
    // HINT: O(1) 直接返回。
    // HINT: 无需遍历所有链表。
    return 0;
}

int GraphList::edge_count() const noexcept {
    // TODO: 返回 edge_count_。
    // HINT: O(1) 直接返回。
    // HINT: 统计的是逻辑边数量。
    return 0;
}

bool GraphList::empty() const noexcept {
    // TODO: 判断是否没有边。
    // HINT: 常见条件是 edge_count_ == 0。
    // HINT: 顶点存在但无边时也应视为空图。
    return false;
}

bool GraphList::directed() const noexcept {
    // TODO: 返回 directed_。
    // HINT: O(1) 返回。
    // HINT: 它决定是否需要维护反向边。
    return false;
}

std::string GraphList::to_string() const {
    // TODO: 将所有邻接链表格式化为字符串。
    // HINT: 可按“顶点: 邻接点(w=权值)”形式输出。
    // HINT: 空链表可打印 (empty)。
    throw std::logic_error("TODO: 实现 GraphList::to_string");
}

void GraphList::print_graph(const std::string& label) const {
    // TODO: 输出图的基本信息与邻接表内容。
    // HINT: 复用 to_string()。
    // HINT: 可打印 vertices、edges、directed 等信息。
}

void GraphList::allocate_heads(int vertex_count) {
    // TODO: 分配并初始化表头数组。
    // HINT: 可使用 new EdgeNode*[vertex_count]{}。
    // HINT: vertex_count 为 0 时可令 heads_ 为 nullptr。
}

void GraphList::release_all() noexcept {
    // TODO: 释放每个顶点对应的邻接链表。
    // HINT: 逐顶点遍历，单链表逐结点 delete。
    // HINT: 释放后将 heads_[i] 设为 nullptr。
}

bool GraphList::remove_directed_edge(int from, int to) noexcept {
    // TODO: 在单个邻接链表中删除 from -> to 这条边。
    // HINT: 需要同时维护 current 和 previous。
    // HINT: 注意删除头结点的特殊情况。
    return false;
}

void GraphList::validate_vertex(int vertex) const {
    // TODO: 检查顶点编号是否越界。
    // HINT: 合法范围通常是 [0, vertex_count_)。
    // HINT: 越界时抛出异常更容易定位问题。
}

void GraphList::swap(GraphList& other) noexcept {
    // TODO: 交换 heads_、vertex_count_、edge_count_、directed_。
    // HINT: 可使用 std::swap。
    // HINT: 该函数常用于 copy-and-swap。
}

int main() {
    // 测试用例输入数据（正常）：5 个顶点，添加边 (0,1,2)、(0,2,5)、(1,3,1)、(2,4,3)，执行 neighbors(0)、bfs(0)、remove_edge(0,2)
    // 预期输出提示：邻接表中应出现对应的目标顶点和权值；删除后链表连接仍正确；拷贝后修改副本不影响原图。

    // 测试用例输入数据（边界）：空图或无边图，重复 add_edge(0,1)，remove_edge(2,1)，clear() 后重新加边
    // 预期输出提示：重复加边按设定策略处理；删除不存在边返回失败；clear 后仍可复用。

    // 测试用例输入数据（异常）：add_edge(0,4,1) 或 add_edge(1,2,0)
    // 预期输出提示：顶点越界或非法边权应抛出异常并打印异常信息。

    return 0;
}