#include <algorithm>
#include <iostream>
#include <queue>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <string>
#include <vector>

/**
 * @file bfs_dfs_solution.cpp
 * @brief BFS / DFS 图遍历完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | Graph() | O(V) | 初始化邻接表 |
 * | add_edge | O(1) 均摊 | 邻接表尾插一条边 |
 * | bfs | O(V + E) | 每个点和每条边至多处理常数次 |
 * | bfs_shortest_path | O(V + E) | BFS + parent 恢复路径 |
 * | dfs_recursive / dfs_iterative | O(V + E) | 系统遍历全部可达区域 |
 * | connected_components | O(V + E) | 对每个未访问点启动一次 DFS |
 * | topological_sort | O(V + E) | Kahn 算法统计入度并删边 |
 */

class Graph {
public:
    /** @brief 构造图。 @param vertex_count 顶点数。 @param directed 是否为有向图。 @return 无。 @complexity O(V) @throws 若顶点数为负则抛出 std::invalid_argument。 */
    explicit Graph(int vertex_count, bool directed = false)
        : adj_(static_cast<std::size_t>(vertex_count)), directed_(directed) {
        if (vertex_count < 0) {
            throw std::invalid_argument("顶点数不能为负数");
        }
    }

    /** @brief 添加边。 @param from 起点。 @param to 终点。 @return 无。 @complexity O(1) 均摊 @throws 若顶点越界则抛出 std::out_of_range。 */
    void add_edge(int from, int to) {
        validate_vertex(from);
        validate_vertex(to);
        adj_[static_cast<std::size_t>(from)].push_back(to);
        if (!directed_) {
            adj_[static_cast<std::size_t>(to)].push_back(from);
        }
    }

    /** @brief 宽度优先遍历。 @param start 起点。 @return 遍历顺序。 @complexity O(V + E) @throws 若顶点越界则抛出 std::out_of_range。 */
    std::vector<int> bfs(int start) const {
        validate_vertex(start);
        std::vector<int> order;
        std::vector<bool> visited(adj_.size(), false);
        std::queue<int> q;

        visited[static_cast<std::size_t>(start)] = true;
        q.push(start);

        while (!q.empty()) {
            const int vertex = q.front();
            q.pop();
            order.push_back(vertex);

            // 为什么这样做：BFS 按层扩张，因此队列中的顶点按“距离起点的层次”推进。
            for (int neighbor : adj_[static_cast<std::size_t>(vertex)]) {
                if (!visited[static_cast<std::size_t>(neighbor)]) {
                    visited[static_cast<std::size_t>(neighbor)] = true;
                    q.push(neighbor);
                }
            }
        }
        // 时间复杂度：O(V + E)，因为每个点最多入队一次，每条边最多检查常数次。
        return order;
    }

    /** @brief 无权图最短路径恢复。 @param start 起点。 @param goal 终点。 @return 从起点到终点的路径，若不可达则返回空数组。 @complexity O(V + E) @throws 若顶点越界则抛出 std::out_of_range。 */
    std::vector<int> bfs_shortest_path(int start, int goal) const {
        validate_vertex(start);
        validate_vertex(goal);
        std::vector<int> parent(adj_.size(), -1);
        std::vector<bool> visited(adj_.size(), false);
        std::queue<int> q;

        visited[static_cast<std::size_t>(start)] = true;
        q.push(start);

        while (!q.empty()) {
            const int vertex = q.front();
            q.pop();
            if (vertex == goal) {
                break;
            }
            for (int neighbor : adj_[static_cast<std::size_t>(vertex)]) {
                if (!visited[static_cast<std::size_t>(neighbor)]) {
                    visited[static_cast<std::size_t>(neighbor)] = true;
                    parent[static_cast<std::size_t>(neighbor)] = vertex;
                    q.push(neighbor);
                }
            }
        }

        if (!visited[static_cast<std::size_t>(goal)]) {
            return {};
        }

        std::vector<int> path;
        for (int current = goal; current != -1; current = parent[static_cast<std::size_t>(current)]) {
            path.push_back(current);
        }
        std::reverse(path.begin(), path.end());
        return path;
    }

    /** @brief 递归 DFS。 @param start 起点。 @return 遍历顺序。 @complexity O(V + E) @throws 若顶点越界则抛出 std::out_of_range。 */
    std::vector<int> dfs_recursive(int start) const {
        validate_vertex(start);
        std::vector<int> order;
        std::vector<bool> visited(adj_.size(), false);
        dfs_recursive_impl(start, visited, order);
        return order;
    }

    /** @brief 迭代 DFS。 @param start 起点。 @return 遍历顺序。 @complexity O(V + E) @throws 若顶点越界则抛出 std::out_of_range。 */
    std::vector<int> dfs_iterative(int start) const {
        validate_vertex(start);
        std::vector<int> order;
        std::vector<bool> visited(adj_.size(), false);
        std::stack<int> st;
        st.push(start);

        while (!st.empty()) {
            const int vertex = st.top();
            st.pop();
            if (visited[static_cast<std::size_t>(vertex)]) {
                continue;
            }
            visited[static_cast<std::size_t>(vertex)] = true;
            order.push_back(vertex);

            // 为什么这样做：逆序入栈可以让弹出顺序更接近递归 DFS 的邻接访问顺序。
            const auto& neighbors = adj_[static_cast<std::size_t>(vertex)];
            for (auto it = neighbors.rbegin(); it != neighbors.rend(); ++it) {
                if (!visited[static_cast<std::size_t>(*it)]) {
                    st.push(*it);
                }
            }
        }
        return order;
    }

    /** @brief 统计连通分量。 @param 无。 @return 每个连通分量的顶点集合。 @complexity O(V + E) @throws 若图为有向图则抛出 std::logic_error。 */
    std::vector<std::vector<int>> connected_components() const {
        if (directed_) {
            throw std::logic_error("connected_components 当前仅示范无向图");
        }
        std::vector<std::vector<int>> components;
        std::vector<bool> visited(adj_.size(), false);
        for (int vertex = 0; vertex < static_cast<int>(adj_.size()); ++vertex) {
            if (visited[static_cast<std::size_t>(vertex)]) {
                continue;
            }
            std::vector<int> component;
            dfs_recursive_impl(vertex, visited, component);
            components.push_back(component);
        }
        return components;
    }

    /** @brief 拓扑排序。 @param 无。 @return 一个合法拓扑序；若有环则抛异常。 @complexity O(V + E) @throws 若图存在环则抛出 std::logic_error。 */
    std::vector<int> topological_sort() const {
        if (!directed_) {
            throw std::logic_error("拓扑排序仅适用于有向图");
        }
        std::vector<int> indegree(adj_.size(), 0);
        for (const auto& neighbors : adj_) {
            for (int neighbor : neighbors) {
                ++indegree[static_cast<std::size_t>(neighbor)];
            }
        }

        std::queue<int> q;
        for (int i = 0; i < static_cast<int>(adj_.size()); ++i) {
            if (indegree[static_cast<std::size_t>(i)] == 0) {
                q.push(i);
            }
        }

        std::vector<int> order;
        while (!q.empty()) {
            const int vertex = q.front();
            q.pop();
            order.push_back(vertex);
            for (int neighbor : adj_[static_cast<std::size_t>(vertex)]) {
                --indegree[static_cast<std::size_t>(neighbor)];
                if (indegree[static_cast<std::size_t>(neighbor)] == 0) {
                    q.push(neighbor);
                }
            }
        }

        if (order.size() != adj_.size()) {
            throw std::logic_error("图中存在环，无法进行拓扑排序");
        }
        return order;
    }

    /** @brief 返回图的字符串表示。 @param 无。 @return 邻接表文本。 @complexity O(V + E) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    std::string to_string() const {
        std::ostringstream out;
        for (std::size_t i = 0; i < adj_.size(); ++i) {
            out << i << ": [";
            for (std::size_t j = 0; j < adj_[i].size(); ++j) {
                out << adj_[i][j];
                if (j + 1 < adj_[i].size()) {
                    out << ", ";
                }
            }
            out << "]";
            if (i + 1 < adj_.size()) {
                out << '\n';
            }
        }
        return out.str();
    }

private:
    std::vector<std::vector<int>> adj_;
    bool directed_;

    /** @brief 递归 DFS 的内部实现。 @param vertex 当前顶点。 @param visited 访问标记。 @param order 输出顺序。 @return 无。 @complexity O(V + E) @throws 不抛出异常。 */
    void dfs_recursive_impl(int vertex, std::vector<bool>& visited, std::vector<int>& order) const {
        visited[static_cast<std::size_t>(vertex)] = true;
        order.push_back(vertex);
        // 为什么这样做：DFS 先深入再回溯，适合系统探索整块可达区域。
        for (int neighbor : adj_[static_cast<std::size_t>(vertex)]) {
            if (!visited[static_cast<std::size_t>(neighbor)]) {
                dfs_recursive_impl(neighbor, visited, order);
            }
        }
    }

    /** @brief 校验顶点。 @param vertex 顶点编号。 @return 无。 @complexity O(1) @throws 若顶点越界则抛出 std::out_of_range。 */
    void validate_vertex(int vertex) const {
        if (vertex < 0 || vertex >= static_cast<int>(adj_.size())) {
            throw std::out_of_range("顶点编号越界");
        }
    }
};

/** @brief 将整数数组格式化为字符串。 @param values 待输出数组。 @return 格式化字符串。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::string vector_to_string(const std::vector<int>& values) {
    std::ostringstream out;
    out << "[";
    for (std::size_t i = 0; i < values.size(); ++i) {
        out << values[i];
        if (i + 1 < values.size()) {
            out << ", ";
        }
    }
    out << "]";
    return out.str();
}

/** @brief 将二维整数数组格式化为字符串。 @param groups 分组数组。 @return 格式化字符串。 @complexity O(元素总数) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::string matrix_to_string(const std::vector<std::vector<int>>& groups) {
    std::ostringstream out;
    out << "[";
    for (std::size_t i = 0; i < groups.size(); ++i) {
        out << vector_to_string(groups[i]);
        if (i + 1 < groups.size()) {
            out << ", ";
        }
    }
    out << "]";
    return out.str();
}

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity O(V + E) @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] BFS、DFS、最短路径、连通分量\n";
    Graph graph(7, false);
    graph.add_edge(0, 1);
    graph.add_edge(0, 2);
    graph.add_edge(1, 3);
    graph.add_edge(2, 4);
    graph.add_edge(4, 5);
    std::cout << graph.to_string() << "\n";
    std::cout << "BFS(0): " << vector_to_string(graph.bfs(0)) << "\n";
    std::cout << "DFS recursive(0): " << vector_to_string(graph.dfs_recursive(0)) << "\n";
    std::cout << "DFS iterative(0): " << vector_to_string(graph.dfs_iterative(0)) << "\n";
    std::cout << "0 -> 5 最短路径: " << vector_to_string(graph.bfs_shortest_path(0, 5)) << "\n";
    std::cout << "连通分量: " << matrix_to_string(graph.connected_components()) << "\n";
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity O(V + E) @throws 传播内部异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 单点图、不可达点、DAG 拓扑序\n";
    Graph single(1, false);
    std::cout << "单点图 BFS(0): " << vector_to_string(single.bfs(0)) << "\n";
    std::cout << "单点图 DFS(0): " << vector_to_string(single.dfs_recursive(0)) << "\n";

    Graph disconnected(4, false);
    disconnected.add_edge(0, 1);
    std::cout << "0 -> 3 最短路径（不可达）: " << vector_to_string(disconnected.bfs_shortest_path(0, 3)) << "\n";

    Graph dag(6, true);
    dag.add_edge(5, 2);
    dag.add_edge(5, 0);
    dag.add_edge(4, 0);
    dag.add_edge(4, 1);
    dag.add_edge(2, 3);
    dag.add_edge(3, 1);
    std::cout << "DAG 拓扑序: " << vector_to_string(dag.topological_sort()) << "\n";
}

/** @brief 运行异常测试。 @param 无。 @return 无。 @complexity O(1) @throws 不主动抛出，内部异常被捕获。 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 顶点越界与有环图拓扑排序\n";
    try {
        Graph graph(3, false);
        graph.bfs(4);
    } catch (const std::exception& e) {
        std::cout << "捕获到顶点异常: " << e.what() << "\n";
    }

    try {
        Graph cycle(3, true);
        cycle.add_edge(0, 1);
        cycle.add_edge(1, 2);
        cycle.add_edge(2, 0);
        (void)cycle.topological_sort();
    } catch (const std::exception& e) {
        std::cout << "捕获到拓扑排序异常: " << e.what() << "\n";
    }
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity O(V + E) @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== BFS / DFS 参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== BFS / DFS 参考实现测试结束 =====\n";
    return 0;
}