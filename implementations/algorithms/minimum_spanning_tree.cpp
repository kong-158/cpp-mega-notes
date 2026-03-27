// 练习文件：最小生成树（Minimum Spanning Tree）
// notes/ 章节路径：
// 1. notes/02_data_structures/08_graphs.md
// 2. notes/02_data_structures/09_advanced_structures.md
// 3. notes/02_data_structures/01_complexity_analysis.md
// 4. notes/04_cs106B/05_graph_theory.md
// 核心知识点列表：
// - 最小生成树定义：在连通无向带权图中选 n-1 条边连接全部顶点且总权值最小
// - Prim：从一个已选顶点集合不断向外扩展最小割边
// - Kruskal：按边权排序，遇到不会成环的边就加入
// - 并查集：用于 Kruskal 中快速判环与合并连通分量
// - 连通性判断：非连通图不存在单棵 MST
// 复杂度总览表（留空让我填）：
// | 算法 / 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <functional>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

struct Edge {
    int from;
    int to;
    int weight;
};

struct MSTResult {
    long long total_weight = 0;
    std::vector<Edge> chosen_edges;
};

std::string edge_to_string(const Edge& edge);
std::string edge_list_to_string(const std::vector<Edge>& edges);

class WeightedUndirectedGraph {
public:
    explicit WeightedUndirectedGraph(int vertex_count);
    void add_edge(int from, int to, int weight);
    int vertex_count() const noexcept;
    const std::vector<std::vector<std::pair<int, int>>>& adjacency() const noexcept;
    const std::vector<Edge>& edges() const noexcept;
    std::string to_string() const;

private:
    std::vector<std::vector<std::pair<int, int>>> adj_;
    std::vector<Edge> edges_;

    void validate_vertex(int vertex) const;
};

class DisjointSetUnion {
public:
    explicit DisjointSetUnion(int n);
    int find(int x);
    bool unite(int a, int b);

private:
    std::vector<int> parent_;
    std::vector<int> rank_;

    void validate_index(int x) const;
};

bool is_connected(const WeightedUndirectedGraph& graph);
MSTResult prim_mst(const WeightedUndirectedGraph& graph, int start = 0);
MSTResult kruskal_mst(const WeightedUndirectedGraph& graph);
bool same_total_weight(const MSTResult& lhs, const MSTResult& rhs);
void benchmark_mst_algorithms(const WeightedUndirectedGraph& graph);

std::string edge_to_string(const Edge& edge) {
    // TODO: 把单条边格式化成字符串。
    // HINT: 可输出形如 (u - v, w=weight)。
    // HINT: 这个辅助函数会被调试输出和测试打印复用。
    throw std::logic_error("TODO: 实现 edge_to_string");
}

std::string edge_list_to_string(const std::vector<Edge>& edges) {
    // TODO: 把边数组格式化输出。
    // HINT: 可以循环调用 edge_to_string。
    // HINT: 注意逗号分隔与首尾方括号。
    throw std::logic_error("TODO: 实现 edge_list_to_string");
}

WeightedUndirectedGraph::WeightedUndirectedGraph(int vertex_count)
    : adj_(static_cast<std::size_t>(vertex_count)) {
    // TODO: 校验顶点数并初始化邻接表。
    // HINT: 若 vertex_count 为负，应直接抛异常。
    // HINT: 邻接表大小通常等于顶点数。
}

void WeightedUndirectedGraph::add_edge(int from, int to, int weight) {
    // TODO: 添加无向带权边，并同步写入边集。
    // HINT: 无向图要在 from 和 to 的邻接表都加记录。
    // HINT: Kruskal 通常直接遍历独立边集更方便。
}

int WeightedUndirectedGraph::vertex_count() const noexcept {
    // TODO: 返回顶点总数。
    // HINT: 可以直接使用 adj_.size()。
    // HINT: 注意返回类型与 size_t 的转换。
    return 0;
}

const std::vector<std::vector<std::pair<int, int>>>& WeightedUndirectedGraph::adjacency() const noexcept {
    // TODO: 返回邻接表常量引用。
    // HINT: const 引用可避免拷贝。
    // HINT: Prim 与连通性判断都需要访问它。
    throw std::logic_error("TODO: 实现 WeightedUndirectedGraph::adjacency");
}

const std::vector<Edge>& WeightedUndirectedGraph::edges() const noexcept {
    // TODO: 返回边集常量引用。
    // HINT: Kruskal 需要直接遍历所有边。
    // HINT: 这里返回引用即可，避免复制。
    throw std::logic_error("TODO: 实现 WeightedUndirectedGraph::edges");
}

std::string WeightedUndirectedGraph::to_string() const {
    // TODO: 按邻接表形式输出整张图。
    // HINT: 可输出形如 0: [(1, w=4), (2, w=3)]。
    // HINT: 使用 ostringstream 更容易拼接多行字符串。
    throw std::logic_error("TODO: 实现 WeightedUndirectedGraph::to_string");
}

void WeightedUndirectedGraph::validate_vertex(int vertex) const {
    // TODO: 校验顶点编号是否合法。
    // HINT: 合法范围一般是 [0, adj_.size())。
    // HINT: 越界时抛异常比静默失败更易调试。
}

DisjointSetUnion::DisjointSetUnion(int n)
    : parent_(static_cast<std::size_t>(n)), rank_(static_cast<std::size_t>(n), 0) {
    // TODO: 初始化并查集。
    // HINT: 每个点一开始的父亲应是自己。
    // HINT: 可配合 iota 快速填充 parent_。
}

int DisjointSetUnion::find(int x) {
    // TODO: 实现带路径压缩的查找。
    // HINT: 若 parent[x] != x，应递归或迭代压缩到根。
    // HINT: 路径压缩能显著优化后续查询。
    throw std::logic_error("TODO: 实现 DisjointSetUnion::find");
}

bool DisjointSetUnion::unite(int a, int b) {
    // TODO: 实现按秩/按大小合并。
    // HINT: 先找两个根，根相同表示已经连通。
    // HINT: 返回值通常用来表示“这条边能不能加入 MST”。
    throw std::logic_error("TODO: 实现 DisjointSetUnion::unite");
}

void DisjointSetUnion::validate_index(int x) const {
    // TODO: 校验并查集下标是否合法。
    // HINT: 下标范围一般是 [0, parent_.size())。
    // HINT: find / unite 入口都可以依赖这个检查。
}

bool is_connected(const WeightedUndirectedGraph& graph) {
    // TODO: 用 BFS/DFS 判断图是否连通。
    // HINT: 空图与单点图通常可以视为连通。
    // HINT: 若最终访问到的顶点数小于 n，则不存在单棵 MST。
    throw std::logic_error("TODO: 实现 is_connected");
}

MSTResult prim_mst(const WeightedUndirectedGraph& graph, int start) {
    // TODO: 使用最小堆实现 Prim 算法。
    // HINT: 堆中可存 (边权, 当前点, 父节点)。
    // HINT: 每次选出跨越已选集合与未选集合的最小边。
    throw std::logic_error("TODO: 实现 prim_mst");
}

MSTResult kruskal_mst(const WeightedUndirectedGraph& graph) {
    // TODO: 实现 Kruskal 算法。
    // HINT: 先按边权升序排序，再用并查集判断是否成环。
    // HINT: 选满 n-1 条边即可停止。
    throw std::logic_error("TODO: 实现 kruskal_mst");
}

bool same_total_weight(const MSTResult& lhs, const MSTResult& rhs) {
    // TODO: 比较两份 MST 结果的总权重是否一致。
    // HINT: 不同 MST 的边集可能不同，但总权值应一致。
    // HINT: 这是对 Prim / Kruskal 结果做交叉验证的简单方式。
    throw std::logic_error("TODO: 实现 same_total_weight");
}

void benchmark_mst_algorithms(const WeightedUndirectedGraph& graph) {
    // TODO: 比较 Prim 与 Kruskal 的运行时间。
    // HINT: 可使用 std::chrono 计时。
    // HINT: 两个算法应在同一张固定测试图上独立运行。
}

int main() {
    // 测试用例输入数据（正常）：6 个顶点的连通带权无向图，含多条可替代边
    // 预期输出提示：Prim 与 Kruskal 的总权重应一致；边数应为 n-1；应打印所选边集。

    // 测试用例输入数据（边界）：空图、单点图、含重边图
    // 预期输出提示：空图和单点图的 MST 总权重为 0；重边图应优先选较小权值的那条边。

    // 测试用例输入数据（异常/性能）：非连通图；固定规模稠密一些的连通图
    // 预期输出提示：非连通图应拒绝生成 MST；应打印 Prim 与 Kruskal 的耗时对比。

    return 0;
}