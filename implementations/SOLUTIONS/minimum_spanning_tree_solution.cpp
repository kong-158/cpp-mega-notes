#include <algorithm>
#include <chrono>
#include <functional>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

/**
 * @file minimum_spanning_tree_solution.cpp
 * @brief 最小生成树（MST）完整参考实现。
 *
 * 复杂度总览表：
 * | 算法 / 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | WeightedUndirectedGraph() | O(V) | 初始化邻接表 |
 * | add_edge | O(1) 均摊 | 无向图邻接表双向加边 |
 * | edges | O(E) | 线性收集边集 |
 * | is_connected | O(V + E) | BFS 判断连通 |
 * | prim_mst | O((V + E) log V) | 最小堆维护割边 |
 * | kruskal_mst | O(E log E) | 排序边 + 并查集判环 |
 * | DisjointSetUnion::find / unite | 近似 O(1) | 路径压缩 + 按秩合并 |
 * | benchmark_mst_algorithms | 取决于被测算法 | 对 Prim / Kruskal 计时 |
 */

struct Edge {
    int from;
    int to;
    int weight;
};

struct MSTResult {
    long long total_weight = 0;
    std::vector<Edge> chosen_edges;
};

/** @brief 将边格式化为字符串。 @param edge 一条边。 @return 字符串表示。 @complexity O(1) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::string edge_to_string(const Edge& edge) {
    std::ostringstream out;
    out << "(" << edge.from << " - " << edge.to << ", w=" << edge.weight << ")";
    return out.str();
}

/** @brief 将边数组格式化为字符串。 @param edges 边数组。 @return 字符串表示。 @complexity O(E) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
std::string edge_list_to_string(const std::vector<Edge>& edges) {
    std::ostringstream out;
    out << "[";
    for (std::size_t i = 0; i < edges.size(); ++i) {
        out << edge_to_string(edges[i]);
        if (i + 1 < edges.size()) {
            out << ", ";
        }
    }
    out << "]";
    return out.str();
}

class WeightedUndirectedGraph {
public:
    /** @brief 构造带权无向图。 @param vertex_count 顶点数。 @return 无。 @complexity O(V) @throws 若顶点数为负则抛出 std::invalid_argument。 */
    explicit WeightedUndirectedGraph(int vertex_count)
        : adj_(static_cast<std::size_t>(vertex_count)) {
        if (vertex_count < 0) {
            throw std::invalid_argument("顶点数不能为负数");
        }
    }

    /** @brief 添加一条无向边。 @param from 起点。 @param to 终点。 @param weight 边权。 @return 无。 @complexity O(1) 均摊 @throws 若顶点越界则抛出 std::out_of_range。 */
    void add_edge(int from, int to, int weight) {
        validate_vertex(from);
        validate_vertex(to);
        // 为什么这样做：无向图中一条边需要在两个端点的邻接表里都出现，遍历时才能双向可达。
        adj_[static_cast<std::size_t>(from)].push_back({to, weight});
        adj_[static_cast<std::size_t>(to)].push_back({from, weight});
        edges_.push_back({from, to, weight});
    }

    /** @brief 获取顶点数。 @param 无。 @return 顶点数。 @complexity O(1) @throws 不抛出异常。 */
    int vertex_count() const noexcept { return static_cast<int>(adj_.size()); }

    /** @brief 获取邻接表。 @param 无。 @return 邻接表常量引用。 @complexity O(1) @throws 不抛出异常。 */
    const std::vector<std::vector<std::pair<int, int>>>& adjacency() const noexcept { return adj_; }

    /** @brief 获取边集。 @param 无。 @return 去重后的无向边数组。 @complexity O(E) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    const std::vector<Edge>& edges() const noexcept { return edges_; }

    /** @brief 输出图的邻接表字符串。 @param 无。 @return 图的文本表示。 @complexity O(V + E) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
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
    std::vector<Edge> edges_;

    /** @brief 校验顶点编号合法性。 @param vertex 顶点编号。 @return 无。 @complexity O(1) @throws 若顶点越界则抛出 std::out_of_range。 */
    void validate_vertex(int vertex) const {
        if (vertex < 0 || vertex >= static_cast<int>(adj_.size())) {
            throw std::out_of_range("顶点编号越界");
        }
    }
};

class DisjointSetUnion {
public:
    /** @brief 构造并查集。 @param n 元素个数。 @return 无。 @complexity O(n) @throws 若 n 为负则抛出 std::invalid_argument。 */
    explicit DisjointSetUnion(int n)
        : parent_(static_cast<std::size_t>(n)), rank_(static_cast<std::size_t>(n), 0) {
        if (n < 0) {
            throw std::invalid_argument("并查集大小不能为负数");
        }
        std::iota(parent_.begin(), parent_.end(), 0);
    }

    /** @brief 查找元素所属集合代表元。 @param x 元素编号。 @return 根节点编号。 @complexity 近似 O(1) @throws 若元素越界则抛出 std::out_of_range。 */
    int find(int x) {
        validate_index(x);
        if (parent_[static_cast<std::size_t>(x)] != x) {
            // 为什么这样做：路径压缩能把访问路径上的节点直接挂到根上，显著降低后续查找开销。
            parent_[static_cast<std::size_t>(x)] = find(parent_[static_cast<std::size_t>(x)]);
        }
        return parent_[static_cast<std::size_t>(x)];
    }

    /** @brief 合并两个集合。 @param a 元素 a。 @param b 元素 b。 @return 若原本不连通并成功合并则返回 true，否则返回 false。 @complexity 近似 O(1) @throws 若元素越界则抛出 std::out_of_range。 */
    bool unite(int a, int b) {
        int root_a = find(a);
        int root_b = find(b);
        if (root_a == root_b) {
            return false;
        }
        // 为什么这样做：按秩合并尽量让树保持矮小，避免并查集退化成链。
        if (rank_[static_cast<std::size_t>(root_a)] < rank_[static_cast<std::size_t>(root_b)]) {
            std::swap(root_a, root_b);
        }
        parent_[static_cast<std::size_t>(root_b)] = root_a;
        if (rank_[static_cast<std::size_t>(root_a)] == rank_[static_cast<std::size_t>(root_b)]) {
            ++rank_[static_cast<std::size_t>(root_a)];
        }
        return true;
    }

private:
    std::vector<int> parent_;
    std::vector<int> rank_;

    /** @brief 校验下标。 @param x 下标。 @return 无。 @complexity O(1) @throws 若下标越界则抛出 std::out_of_range。 */
    void validate_index(int x) const {
        if (x < 0 || x >= static_cast<int>(parent_.size())) {
            throw std::out_of_range("并查集下标越界");
        }
    }
};

/** @brief 判断无向图是否连通。 @param graph 图对象。 @return 若连通则返回 true；空图和单点图视为连通。 @complexity O(V + E) @throws 不抛出异常。 */
bool is_connected(const WeightedUndirectedGraph& graph) {
    const int n = graph.vertex_count();
    if (n <= 1) {
        return true;
    }
    std::vector<bool> visited(static_cast<std::size_t>(n), false);
    std::queue<int> q;
    visited[0] = true;
    q.push(0);
    int visited_count = 0;

    while (!q.empty()) {
        const int u = q.front();
        q.pop();
        ++visited_count;
        for (const auto& [v, weight] : graph.adjacency()[static_cast<std::size_t>(u)]) {
            (void)weight;
            if (!visited[static_cast<std::size_t>(v)]) {
                visited[static_cast<std::size_t>(v)] = true;
                q.push(v);
            }
        }
    }
    // 时间复杂度：O(V + E)，因为每个点入队一次、每条邻接边检查一次。
    return visited_count == n;
}

/** @brief 使用 Prim 算法求最小生成树。 @param graph 连通无向带权图。 @param start 起始顶点。 @return MST 结果。 @complexity O((V + E) log V) @throws 若图不连通或起点非法则抛出异常。 */
MSTResult prim_mst(const WeightedUndirectedGraph& graph, int start = 0) {
    const int n = graph.vertex_count();
    if (n == 0) {
        return {};
    }
    if (start < 0 || start >= n) {
        throw std::out_of_range("Prim 起点越界");
    }
    if (!is_connected(graph)) {
        throw std::logic_error("Prim 要求图连通，否则不存在单棵最小生成树");
    }

    using HeapState = std::tuple<int, int, int>;
    std::priority_queue<HeapState, std::vector<HeapState>, std::greater<HeapState>> min_heap;
    std::vector<bool> in_mst(static_cast<std::size_t>(n), false);
    MSTResult result;

    min_heap.push({0, start, -1});
    while (!min_heap.empty() && result.chosen_edges.size() < static_cast<std::size_t>(n - 1)) {
        const auto [weight, to, parent] = min_heap.top();
        min_heap.pop();
        if (in_mst[static_cast<std::size_t>(to)]) {
            continue;
        }
        in_mst[static_cast<std::size_t>(to)] = true;

        if (parent != -1) {
            // 为什么这样做：Prim 每次取出的都是跨越“已选集合 / 未选集合”割的最小边，因此安全加入 MST。
            result.total_weight += weight;
            result.chosen_edges.push_back({parent, to, weight});
        }
        for (const auto& [next, next_weight] : graph.adjacency()[static_cast<std::size_t>(to)]) {
            if (!in_mst[static_cast<std::size_t>(next)]) {
                min_heap.push({next_weight, next, to});
            }
        }
    }

    if (result.chosen_edges.size() != static_cast<std::size_t>(n - 1)) {
        throw std::logic_error("Prim 未能生成 n-1 条边，图可能不连通");
    }
    // 时间复杂度：O((V + E) log V)，因为堆中每次 push / pop 都是对数级。
    return result;
}

/** @brief 使用 Kruskal 算法求最小生成树。 @param graph 连通无向带权图。 @return MST 结果。 @complexity O(E log E) @throws 若图不连通则抛出 std::logic_error。 */
MSTResult kruskal_mst(const WeightedUndirectedGraph& graph) {
    const int n = graph.vertex_count();
    if (n == 0) {
        return {};
    }
    if (!is_connected(graph)) {
        throw std::logic_error("Kruskal 要求图连通，否则不存在单棵最小生成树");
    }

    std::vector<Edge> edges = graph.edges();
    std::sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        if (a.weight != b.weight) {
            return a.weight < b.weight;
        }
        if (a.from != b.from) {
            return a.from < b.from;
        }
        return a.to < b.to;
    });

    DisjointSetUnion dsu(n);
    MSTResult result;
    for (const Edge& edge : edges) {
        // 为什么这样做：Kruskal 按边权从小到大尝试加入，只要两端当前不连通，就不会形成环。
        if (dsu.unite(edge.from, edge.to)) {
            result.total_weight += edge.weight;
            result.chosen_edges.push_back(edge);
            if (result.chosen_edges.size() == static_cast<std::size_t>(n - 1)) {
                break;
            }
        }
    }

    if (result.chosen_edges.size() != static_cast<std::size_t>(n - 1)) {
        throw std::logic_error("Kruskal 未能生成 n-1 条边，图可能不连通");
    }
    // 时间复杂度：O(E log E)，因为主耗时来自对全部边按权排序。
    return result;
}

/** @brief 比较两种 MST 算法结果是否一致。 @param lhs 结果一。 @param rhs 结果二。 @return 若总权重相同返回 true。 @complexity O(1) @throws 不抛出异常。 */
bool same_total_weight(const MSTResult& lhs, const MSTResult& rhs) {
    return lhs.total_weight == rhs.total_weight;
}

/** @brief 计时辅助函数。 @param name 名称。 @param fn 被测函数。 @return 无。 @complexity 取决于 fn。 @throws 传播内部异常。 */
void timed_run(const std::string& name, const std::function<void()>& fn) {
    const auto start = std::chrono::steady_clock::now();
    fn();
    const auto end = std::chrono::steady_clock::now();
    std::cout << std::left << std::setw(12) << name << ": "
              << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count()
              << " us\n";
}

/** @brief 对 Prim 与 Kruskal 做性能对比。 @param graph 测试图。 @return 无。 @complexity 取决于 Prim 与 Kruskal 总耗时。 @throws 传播内部异常。 */
void benchmark_mst_algorithms(const WeightedUndirectedGraph& graph) {
    timed_run("Prim", [&]() { (void)prim_mst(graph, 0); });
    timed_run("Kruskal", [&]() { (void)kruskal_mst(graph); });
}

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity 取决于图规模与算法总耗时。 @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 连通带权无向图的 MST\n";
    WeightedUndirectedGraph graph(6);
    graph.add_edge(0, 1, 4);
    graph.add_edge(0, 2, 3);
    graph.add_edge(1, 2, 1);
    graph.add_edge(1, 3, 2);
    graph.add_edge(2, 3, 4);
    graph.add_edge(3, 4, 2);
    graph.add_edge(4, 5, 6);
    graph.add_edge(2, 5, 7);
    std::cout << graph.to_string() << "\n";

    const MSTResult prim_result = prim_mst(graph, 0);
    const MSTResult kruskal_result = kruskal_mst(graph);
    std::cout << "Prim 总权重: " << prim_result.total_weight << "\n";
    std::cout << "Prim 选边: " << edge_list_to_string(prim_result.chosen_edges) << "\n";
    std::cout << "Kruskal 总权重: " << kruskal_result.total_weight << "\n";
    std::cout << "Kruskal 选边: " << edge_list_to_string(kruskal_result.chosen_edges) << "\n";
    std::cout << "两者总权重一致: " << (same_total_weight(prim_result, kruskal_result) ? "true" : "false") << "\n";
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity 取决于图规模与算法总耗时。 @throws 传播内部异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 空图、单点图、重边图\n";
    WeightedUndirectedGraph empty_graph(0);
    const MSTResult empty_prim = prim_mst(empty_graph);
    const MSTResult empty_kruskal = kruskal_mst(empty_graph);
    std::cout << "空图 Prim 总权重: " << empty_prim.total_weight << ", 边数: " << empty_prim.chosen_edges.size() << "\n";
    std::cout << "空图 Kruskal 总权重: " << empty_kruskal.total_weight << ", 边数: " << empty_kruskal.chosen_edges.size() << "\n";

    WeightedUndirectedGraph single(1);
    const MSTResult single_result = prim_mst(single, 0);
    std::cout << "单点图 Prim 总权重: " << single_result.total_weight << ", 边数: " << single_result.chosen_edges.size() << "\n";

    WeightedUndirectedGraph multi_edge(3);
    multi_edge.add_edge(0, 1, 10);
    multi_edge.add_edge(0, 1, 2);
    multi_edge.add_edge(1, 2, 3);
    multi_edge.add_edge(0, 2, 100);
    const MSTResult multi_result = kruskal_mst(multi_edge);
    std::cout << "重边图 Kruskal 总权重: " << multi_result.total_weight << "\n";
    std::cout << "重边图 选边: " << edge_list_to_string(multi_result.chosen_edges) << "\n";
}

/** @brief 运行异常与性能测试。 @param 无。 @return 无。 @complexity 取决于图规模与算法总耗时。 @throws 不主动抛出，内部异常被捕获。 */
void run_exception_and_performance_tests() {
    std::cout << "\n[异常与性能测试] 非连通图与性能比较\n";
    try {
        WeightedUndirectedGraph disconnected(4);
        disconnected.add_edge(0, 1, 1);
        disconnected.add_edge(2, 3, 2);
        (void)prim_mst(disconnected, 0);
    } catch (const std::exception& e) {
        std::cout << "Prim 捕获异常: " << e.what() << "\n";
    }

    try {
        WeightedUndirectedGraph disconnected(4);
        disconnected.add_edge(0, 1, 1);
        disconnected.add_edge(2, 3, 2);
        (void)kruskal_mst(disconnected);
    } catch (const std::exception& e) {
        std::cout << "Kruskal 捕获异常: " << e.what() << "\n";
    }

    WeightedUndirectedGraph perf_graph(120);
    for (int i = 0; i < 119; ++i) {
        perf_graph.add_edge(i, i + 1, 1 + i % 7);
        if (i + 2 < 120) {
            perf_graph.add_edge(i, i + 2, 2 + i % 11);
        }
        if (i + 5 < 120) {
            perf_graph.add_edge(i, i + 5, 3 + i % 13);
        }
    }
    benchmark_mst_algorithms(perf_graph);
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity 取决于测试规模与算法总耗时。 @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== 最小生成树参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_and_performance_tests();
    std::cout << "===== 最小生成树参考实现测试结束 =====\n";
    return 0;
}