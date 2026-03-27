#include <algorithm>
#include <chrono>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

/**
 * @file shortest_path_solution.cpp
 * @brief 最短路径算法完整参考实现。
 *
 * 复杂度总览表：
 * | 算法 / 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | WeightedGraph() | O(V) | 初始化邻接表 |
 * | add_edge | O(1) 均摊 | 邻接表追加边 |
 * | bfs_shortest_path_unweighted | O(V + E) | 无权图按层扩张 |
 * | dijkstra | O((V + E) log V) | 优先队列反复取当前最短前沿 |
 * | bellman_ford | O(VE) | 重复进行 V-1 轮松弛 |
 * | floyd_warshall | O(V^3) | 枚举中转点进行全源最短路更新 |
 * | restore_path | O(路径长度) | 按 parent 反向恢复 |
 */

class WeightedGraph {
public:
    /** @brief 构造带权图。 @param vertex_count 顶点数。 @param directed 是否为有向图。 @return 无。 @complexity O(V) @throws 若顶点数为负则抛出 std::invalid_argument。 */
    explicit WeightedGraph(int vertex_count, bool directed = true)
        : adj_(static_cast<std::size_t>(vertex_count)), directed_(directed) {
        if (vertex_count < 0) {
            throw std::invalid_argument("顶点数不能为负数");
        }
    }

    /** @brief 添加边。 @param from 起点。 @param to 终点。 @param weight 边权。 @return 无。 @complexity O(1) 均摊 @throws 若顶点越界则抛出 std::out_of_range。 */
    void add_edge(int from, int to, int weight) {
        validate_vertex(from);
        validate_vertex(to);
        adj_[static_cast<std::size_t>(from)].push_back({to, weight});
        if (!directed_) {
            adj_[static_cast<std::size_t>(to)].push_back({from, weight});
        }
    }

    /** @brief 获取顶点数。 @param 无。 @return 顶点数。 @complexity O(1) @throws 不抛出异常。 */
    int vertex_count() const noexcept { return static_cast<int>(adj_.size()); }

    /** @brief 获取邻接表。 @param 无。 @return 邻接表常量引用。 @complexity O(1) @throws 不抛出异常。 */
    const std::vector<std::vector<std::pair<int, int>>>& adjacency() const noexcept { return adj_; }

    /** @brief 获取边集。 @param 无。 @return 边集三元组 (u,v,w)。 @complexity O(E) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    std::vector<std::tuple<int, int, int>> edges() const {
        std::vector<std::tuple<int, int, int>> result;
        for (int u = 0; u < static_cast<int>(adj_.size()); ++u) {
            for (const auto& [v, w] : adj_[static_cast<std::size_t>(u)]) {
                result.emplace_back(u, v, w);
            }
        }
        return result;
    }

    /** @brief 转为字符串。 @param 无。 @return 邻接表文本。 @complexity O(V + E) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    std::string to_string() const {
        std::ostringstream out;
        for (std::size_t i = 0; i < adj_.size(); ++i) {
            out << i << ": [";
            for (std::size_t j = 0; j < adj_[i].size(); ++j) {
                out << "(" << adj_[i][j].first << ", w=" << adj_[i][j].second << ")";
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
    std::vector<std::vector<std::pair<int, int>>> adj_;
    bool directed_;

    /** @brief 校验顶点编号。 @param vertex 顶点。 @return 无。 @complexity O(1) @throws 若顶点越界则抛出 std::out_of_range。 */
    void validate_vertex(int vertex) const {
        if (vertex < 0 || vertex >= static_cast<int>(adj_.size())) {
            throw std::out_of_range("顶点编号越界");
        }
    }
};

struct ShortestPathResult {
    std::vector<long long> distance;
    std::vector<int> parent;
};

/** @brief 格式化整数数组。 @param values 数组。 @return 字符串。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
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

/** @brief 格式化 long long 数组。 @param values 数组。 @return 字符串。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::string long_vector_to_string(const std::vector<long long>& values) {
    std::ostringstream out;
    out << "[";
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (values[i] >= std::numeric_limits<long long>::max() / 8) {
            out << "INF";
        } else {
            out << values[i];
        }
        if (i + 1 < values.size()) {
            out << ", ";
        }
    }
    out << "]";
    return out.str();
}

/** @brief 按 parent 数组恢复路径。 @param start 起点。 @param goal 终点。 @param parent 前驱数组。 @return 恢复出的路径；若不可达返回空数组。 @complexity O(路径长度) @throws 若顶点非法则抛出 std::out_of_range。 */
std::vector<int> restore_path(int start, int goal, const std::vector<int>& parent) {
    if (start < 0 || goal < 0 || start >= static_cast<int>(parent.size()) || goal >= static_cast<int>(parent.size())) {
        throw std::out_of_range("restore_path 顶点非法");
    }
    std::vector<int> path;
    for (int current = goal; current != -1; current = parent[static_cast<std::size_t>(current)]) {
        path.push_back(current);
        if (current == start) {
            break;
        }
    }
    if (path.empty() || path.back() != start) {
        return {};
    }
    std::reverse(path.begin(), path.end());
    return path;
}

/** @brief 无权图 BFS 最短路。 @param graph 图。 @param start 起点。 @return 最短路结果。 @complexity O(V + E) @throws 若起点非法则抛出 std::out_of_range。 */
ShortestPathResult bfs_shortest_path_unweighted(const WeightedGraph& graph, int start) {
    const int n = graph.vertex_count();
    if (start < 0 || start >= n) {
        throw std::out_of_range("起点越界");
    }
    const long long inf = std::numeric_limits<long long>::max() / 4;
    ShortestPathResult result{std::vector<long long>(static_cast<std::size_t>(n), inf), std::vector<int>(static_cast<std::size_t>(n), -1)};
    std::queue<int> q;
    result.distance[static_cast<std::size_t>(start)] = 0;
    q.push(start);

    while (!q.empty()) {
        const int u = q.front();
        q.pop();
        for (const auto& [v, w] : graph.adjacency()[static_cast<std::size_t>(u)]) {
            (void)w;
            if (result.distance[static_cast<std::size_t>(v)] == inf) {
                // 为什么这样做：无权图中第一次到达某点时，层数就是最少边数。
                result.distance[static_cast<std::size_t>(v)] = result.distance[static_cast<std::size_t>(u)] + 1;
                result.parent[static_cast<std::size_t>(v)] = u;
                q.push(v);
            }
        }
    }
    return result;
}

/** @brief Dijkstra 单源最短路。 @param graph 图。 @param start 起点。 @return 最短路结果。 @complexity O((V + E) log V) @throws 若存在负权边或起点非法则抛出异常。 */
ShortestPathResult dijkstra(const WeightedGraph& graph, int start) {
    const int n = graph.vertex_count();
    if (start < 0 || start >= n) {
        throw std::out_of_range("起点越界");
    }
    const long long inf = std::numeric_limits<long long>::max() / 4;
    ShortestPathResult result{std::vector<long long>(static_cast<std::size_t>(n), inf), std::vector<int>(static_cast<std::size_t>(n), -1)};

    using State = std::pair<long long, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    result.distance[static_cast<std::size_t>(start)] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        const auto [dist_u, u] = pq.top();
        pq.pop();
        if (dist_u != result.distance[static_cast<std::size_t>(u)]) {
            continue;
        }
        for (const auto& [v, w] : graph.adjacency()[static_cast<std::size_t>(u)]) {
            if (w < 0) {
                throw std::invalid_argument("Dijkstra 不适用于负权边");
            }
            // 为什么这样做：若经过 u 到 v 更短，就用“松弛”更新答案并继续扩张前沿。
            if (result.distance[static_cast<std::size_t>(u)] + w < result.distance[static_cast<std::size_t>(v)]) {
                result.distance[static_cast<std::size_t>(v)] = result.distance[static_cast<std::size_t>(u)] + w;
                result.parent[static_cast<std::size_t>(v)] = u;
                pq.push({result.distance[static_cast<std::size_t>(v)], v});
            }
        }
    }
    // 时间复杂度：O((V + E) log V)，因为优先队列中的 push/pop 都是对数级。
    return result;
}

/** @brief Bellman-Ford 单源最短路。 @param graph 图。 @param start 起点。 @return 最短路结果。 @complexity O(VE) @throws 若检测到负环或起点非法则抛出异常。 */
ShortestPathResult bellman_ford(const WeightedGraph& graph, int start) {
    const int n = graph.vertex_count();
    if (start < 0 || start >= n) {
        throw std::out_of_range("起点越界");
    }
    const long long inf = std::numeric_limits<long long>::max() / 4;
    ShortestPathResult result{std::vector<long long>(static_cast<std::size_t>(n), inf), std::vector<int>(static_cast<std::size_t>(n), -1)};
    const auto edges = graph.edges();
    result.distance[static_cast<std::size_t>(start)] = 0;

    for (int round = 1; round <= n - 1; ++round) {
        bool updated = false;
        for (const auto& [u, v, w] : edges) {
            if (result.distance[static_cast<std::size_t>(u)] == inf) {
                continue;
            }
            if (result.distance[static_cast<std::size_t>(u)] + w < result.distance[static_cast<std::size_t>(v)]) {
                result.distance[static_cast<std::size_t>(v)] = result.distance[static_cast<std::size_t>(u)] + w;
                result.parent[static_cast<std::size_t>(v)] = u;
                updated = true;
            }
        }
        // 为什么这样做：若某一轮没有更新，说明最短路已经稳定，可提前结束。
        if (!updated) {
            break;
        }
    }

    for (const auto& [u, v, w] : edges) {
        if (result.distance[static_cast<std::size_t>(u)] != inf &&
            result.distance[static_cast<std::size_t>(u)] + w < result.distance[static_cast<std::size_t>(v)]) {
            throw std::logic_error("图中存在可达负环");
        }
    }
    // 时间复杂度：O(VE)，因为最多进行 V-1 轮，每轮都扫描全部边。
    return result;
}

/** @brief Floyd-Warshall 全源最短路。 @param graph 图。 @return 距离矩阵。 @complexity O(V^3) @throws 不抛出异常。 */
std::vector<std::vector<long long>> floyd_warshall(const WeightedGraph& graph) {
    const int n = graph.vertex_count();
    const long long inf = std::numeric_limits<long long>::max() / 4;
    std::vector<std::vector<long long>> dist(static_cast<std::size_t>(n), std::vector<long long>(static_cast<std::size_t>(n), inf));

    for (int i = 0; i < n; ++i) {
        dist[static_cast<std::size_t>(i)][static_cast<std::size_t>(i)] = 0;
    }
    for (int u = 0; u < n; ++u) {
        for (const auto& [v, w] : graph.adjacency()[static_cast<std::size_t>(u)]) {
            dist[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)] = std::min(dist[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)], static_cast<long long>(w));
        }
    }

    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (dist[static_cast<std::size_t>(i)][static_cast<std::size_t>(k)] == inf ||
                    dist[static_cast<std::size_t>(k)][static_cast<std::size_t>(j)] == inf) {
                    continue;
                }
                // 为什么这样做：枚举“最后一个中转点 k”，尝试用 i->k->j 改进当前答案。
                dist[static_cast<std::size_t>(i)][static_cast<std::size_t>(j)] = std::min(
                    dist[static_cast<std::size_t>(i)][static_cast<std::size_t>(j)],
                    dist[static_cast<std::size_t>(i)][static_cast<std::size_t>(k)] + dist[static_cast<std::size_t>(k)][static_cast<std::size_t>(j)]);
            }
        }
    }
    // 时间复杂度：O(V^3)，因为三重循环分别枚举 k、i、j。
    return dist;
}

/** @brief 格式化距离矩阵。 @param matrix 距离矩阵。 @return 字符串。 @complexity O(V^2) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::string matrix_to_string(const std::vector<std::vector<long long>>& matrix) {
    std::ostringstream out;
    for (std::size_t i = 0; i < matrix.size(); ++i) {
        out << long_vector_to_string(matrix[i]);
        if (i + 1 < matrix.size()) {
            out << '\n';
        }
    }
    return out.str();
}

/** @brief 比较不同最短路算法性能。 @param graph 测试图。 @param start 起点。 @return 无。 @complexity 取决于所比较算法总耗时。 @throws 传播内部异常。 */
void benchmark_algorithms(const WeightedGraph& graph, int start) {
    using Clock = std::chrono::steady_clock;
    auto measure = [&](const std::string& name, const std::function<void()>& fn) {
        const auto begin = Clock::now();
        fn();
        const auto end = Clock::now();
        std::cout << name << ": "
                  << std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count()
                  << " us\n";
    };

    measure("Dijkstra", [&]() { (void)dijkstra(graph, start); });
    measure("Bellman-Ford", [&]() { (void)bellman_ford(graph, start); });
    measure("Floyd-Warshall", [&]() { (void)floyd_warshall(graph); });
}

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity 取决于算法本身。 @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] BFS / Dijkstra / Bellman-Ford / Floyd-Warshall\n";
    WeightedGraph graph(6, true);
    graph.add_edge(0, 1, 4);
    graph.add_edge(0, 2, 2);
    graph.add_edge(1, 2, 5);
    graph.add_edge(1, 3, 10);
    graph.add_edge(2, 4, 3);
    graph.add_edge(4, 3, 4);
    graph.add_edge(3, 5, 11);
    graph.add_edge(4, 5, 2);
    std::cout << graph.to_string() << "\n";

    const auto dijkstra_result = dijkstra(graph, 0);
    std::cout << "Dijkstra 距离: " << long_vector_to_string(dijkstra_result.distance) << "\n";
    std::cout << "Dijkstra 0->5 路径: " << vector_to_string(restore_path(0, 5, dijkstra_result.parent)) << "\n";

    const auto bellman_result = bellman_ford(graph, 0);
    std::cout << "Bellman-Ford 距离: " << long_vector_to_string(bellman_result.distance) << "\n";

    std::cout << "Floyd-Warshall 距离矩阵:\n" << matrix_to_string(floyd_warshall(graph)) << "\n";
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity 取决于算法本身。 @throws 传播内部异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 单点图、不可达点、含负边但无负环\n";
    WeightedGraph single(1, true);
    const auto single_result = dijkstra(single, 0);
    std::cout << "单点图距离: " << long_vector_to_string(single_result.distance) << "\n";

    WeightedGraph disconnected(4, true);
    disconnected.add_edge(0, 1, 1);
    const auto disconnected_result = bellman_ford(disconnected, 0);
    std::cout << "不可达图 Bellman-Ford 距离: " << long_vector_to_string(disconnected_result.distance) << "\n";
    std::cout << "0->3 路径: " << vector_to_string(restore_path(0, 3, disconnected_result.parent)) << "\n";

    WeightedGraph negative_edges(5, true);
    negative_edges.add_edge(0, 1, 6);
    negative_edges.add_edge(0, 2, 7);
    negative_edges.add_edge(1, 3, 5);
    negative_edges.add_edge(1, 4, -4);
    negative_edges.add_edge(2, 3, -3);
    negative_edges.add_edge(3, 1, -2);
    negative_edges.add_edge(4, 3, 7);
    const auto negative_result = bellman_ford(negative_edges, 0);
    std::cout << "含负边图 Bellman-Ford 距离: " << long_vector_to_string(negative_result.distance) << "\n";
}

/** @brief 运行异常与性能测试。 @param 无。 @return 无。 @complexity 取决于算法本身。 @throws 不主动抛出，内部异常被捕获。 */
void run_exception_and_performance_tests() {
    std::cout << "\n[异常与性能测试] 负权边、负环、算法耗时比较\n";
    try {
        WeightedGraph invalid_for_dijkstra(3, true);
        invalid_for_dijkstra.add_edge(0, 1, -1);
        invalid_for_dijkstra.add_edge(1, 2, 2);
        (void)dijkstra(invalid_for_dijkstra, 0);
    } catch (const std::exception& e) {
        std::cout << "捕获到 Dijkstra 异常: " << e.what() << "\n";
    }

    try {
        WeightedGraph negative_cycle(3, true);
        negative_cycle.add_edge(0, 1, 1);
        negative_cycle.add_edge(1, 2, -2);
        negative_cycle.add_edge(2, 1, -2);
        (void)bellman_ford(negative_cycle, 0);
    } catch (const std::exception& e) {
        std::cout << "捕获到负环异常: " << e.what() << "\n";
    }

    WeightedGraph perf_graph(30, true);
    for (int i = 0; i < 29; ++i) {
        perf_graph.add_edge(i, i + 1, 1 + i % 5);
        if (i + 2 < 30) {
            perf_graph.add_edge(i, i + 2, 2 + i % 7);
        }
        if (i + 3 < 30) {
            perf_graph.add_edge(i, i + 3, 3 + i % 11);
        }
    }
    benchmark_algorithms(perf_graph, 0);
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity 取决于测试规模与算法总耗时。 @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== 最短路径参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_and_performance_tests();
    std::cout << "===== 最短路径参考实现测试结束 =====\n";
    return 0;
}