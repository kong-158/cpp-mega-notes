// 练习文件：BFS 与 DFS
// notes/ 章节路径：
// 1. notes/04_cs106B/05_graph_theory.md
// 2. notes/02_data_structures/08_graphs.md
// 3. notes/02_data_structures/01_complexity_analysis.md
// 4. notes/03_cs106L/03_stl_containers.md
// 核心知识点列表：
// - 邻接表图的建模与遍历
// - BFS 的按层扩张与无权最短路
// - DFS 的递归写法与迭代写法
// - visited 标记、防止环导致重复访问
// - 连通分量与拓扑排序的基本思想
// 复杂度总览表（留空让我填）：
// | 操作 | 时间复杂度 | 说明 |
// | --- | --- | --- |
// |  |  |  |
// |  |  |  |
// |  |  |  |

#include <queue>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <string>
#include <vector>

class Graph {
public:
    explicit Graph(int vertex_count, bool directed = false);
    void add_edge(int from, int to);
    std::vector<int> bfs(int start) const;
    std::vector<int> bfs_shortest_path(int start, int goal) const;
    std::vector<int> dfs_recursive(int start) const;
    std::vector<int> dfs_iterative(int start) const;
    std::vector<std::vector<int>> connected_components() const;
    std::vector<int> topological_sort() const;
    std::string to_string() const;

private:
    std::vector<std::vector<int>> adj_;
    bool directed_;

    void dfs_recursive_impl(int vertex, std::vector<bool>& visited, std::vector<int>& order) const;
    void validate_vertex(int vertex) const;
};

std::string vector_to_string(const std::vector<int>& values);
std::string matrix_to_string(const std::vector<std::vector<int>>& groups);

Graph::Graph(int vertex_count, bool directed)
    : adj_(static_cast<std::size_t>(vertex_count)), directed_(directed) {
    // TODO: 校验顶点数并初始化邻接表。
    // HINT: 若 vertex_count 为负，应抛出异常。
    // HINT: adj_ 的大小通常直接等于顶点数。
}

void Graph::add_edge(int from, int to) {
    // TODO: 添加一条边；若是无向图，还要补一条反向边。
    // HINT: 先调用 validate_vertex 检查端点合法性。
    // HINT: 邻接表常用 push_back 追加邻居。
}

std::vector<int> Graph::bfs(int start) const {
    // TODO: 使用队列完成 BFS，返回访问顺序。
    // HINT: visited 最好在“入队时”标记。
    // HINT: 队列天然保证按层推进。
    throw std::logic_error("TODO: 实现 Graph::bfs");
}

std::vector<int> Graph::bfs_shortest_path(int start, int goal) const {
    // TODO: 用 BFS 记录 parent，恢复 start 到 goal 的无权最短路径。
    // HINT: 如果 goal 不可达，应返回空数组。
    // HINT: 路径恢复通常从 goal 反向沿 parent 回溯，再 reverse。
    throw std::logic_error("TODO: 实现 Graph::bfs_shortest_path");
}

std::vector<int> Graph::dfs_recursive(int start) const {
    // TODO: 封装递归 DFS 入口。
    // HINT: 创建 visited 和 order，再调用 dfs_recursive_impl。
    // HINT: 别忘了先检查 start 合法。
    throw std::logic_error("TODO: 实现 Graph::dfs_recursive");
}

std::vector<int> Graph::dfs_iterative(int start) const {
    // TODO: 使用栈模拟 DFS，返回访问顺序。
    // HINT: 为了更接近递归版本顺序，通常可以逆序压栈邻居。
    // HINT: 注意避免同一顶点被重复处理。
    throw std::logic_error("TODO: 实现 Graph::dfs_iterative");
}

std::vector<std::vector<int>> Graph::connected_components() const {
    // TODO: 统计无向图的连通分量。
    // HINT: 外层遍历所有顶点，遇到未访问顶点就启动一次 DFS。
    // HINT: 每次 DFS 收集到的顶点集合就是一个分量。
    throw std::logic_error("TODO: 实现 Graph::connected_components");
}

std::vector<int> Graph::topological_sort() const {
    // TODO: 对有向无环图实现 Kahn 拓扑排序。
    // HINT: 先统计每个顶点的入度，再把入度为 0 的顶点入队。
    // HINT: 如果最终输出长度不足顶点数，说明图中有环。
    throw std::logic_error("TODO: 实现 Graph::topological_sort");
}

std::string Graph::to_string() const {
    // TODO: 以邻接表形式格式化整张图。
    // HINT: 可按“顶点: [邻居列表]”逐行输出。
    // HINT: 使用 std::ostringstream 拼接更方便。
    throw std::logic_error("TODO: 实现 Graph::to_string");
}

void Graph::dfs_recursive_impl(int vertex, std::vector<bool>& visited, std::vector<int>& order) const {
    // TODO: 实现递归 DFS 的核心逻辑。
    // HINT: 先标记当前顶点已访问，再递归未访问邻居。
    // HINT: order.push_back(vertex) 的位置会影响遍历输出顺序。
}

void Graph::validate_vertex(int vertex) const {
    // TODO: 检查顶点是否在 [0, adj_.size()) 范围内。
    // HINT: 非法顶点应抛出异常。
    // HINT: 统一封装后可被多个接口复用。
}

std::string vector_to_string(const std::vector<int>& values) {
    // TODO: 格式化一维整数数组。
    // HINT: 输出形如 [0, 1, 2]。
    // HINT: 可复用到 BFS / DFS / 路径打印。
    throw std::logic_error("TODO: 实现 vector_to_string");
}

std::string matrix_to_string(const std::vector<std::vector<int>>& groups) {
    // TODO: 格式化二维整数数组。
    // HINT: 外层是分量列表，内层是每个分量的顶点列表。
    // HINT: 可以复用 vector_to_string 处理每一行。
    throw std::logic_error("TODO: 实现 matrix_to_string");
}

int main() {
    // 测试用例输入数据（正常）：无向图 7 个顶点，边 (0,1)(0,2)(1,3)(2,4)(4,5)
    // 预期输出提示：BFS、DFS 访问顺序应合理；0 到 5 的最短路径应成功恢复；连通分量应包含孤立点。 

    // 测试用例输入数据（边界）：单点图；部分顶点不可达；一个 DAG 用于拓扑排序
    // 预期输出提示：单点图遍历应只输出自身；不可达路径返回空数组；DAG 应输出合法拓扑序。

    // 测试用例输入数据（异常）：bfs(4) 但图只有 3 个顶点；有环有向图进行拓扑排序
    // 预期输出提示：越界访问和有环拓扑排序都应抛异常并打印异常信息。

    return 0;
}