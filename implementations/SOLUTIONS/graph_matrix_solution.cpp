#include <iomanip>
#include <iostream>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

/**
 * @file graph_matrix_solution.cpp
 * @brief 邻接矩阵图完整参考实现。
 *
 * 复杂度总览表：
 * | 操作 | 时间复杂度 | 说明 |
 * | --- | --- | --- |
 * | GraphMatrix() | O(V^2) | 初始化邻接矩阵 |
 * | 拷贝构造 | O(V^2) | 深拷贝整个矩阵 |
 * | 移动构造 | O(1) | 接管矩阵指针 |
 * | 拷贝赋值 | O(V^2) | copy-and-swap |
 * | 移动赋值 | O(1) | 释放旧资源后接管 |
 * | 析构 / clear | O(V^2) / O(1) | 释放矩阵或重置边 |
 * | add_edge / remove_edge / has_edge / edge_weight | O(1) | 直接按下标访问 |
 * | neighbors | O(V) | 扫描一整行 |
 * | bfs | O(V^2) | 邻接矩阵下每次扩展需扫全行 |
 * | to_string / print_graph | O(V^2) | 输出整个矩阵 |
 */
class GraphMatrix {
public:
    /** @brief 构造图。 @param vertex_count 顶点数。 @param directed 是否为有向图。 @return 无。 @complexity O(V^2) @throws 若顶点数非法则抛出 std::invalid_argument。 */
    explicit GraphMatrix(int vertex_count = 0, bool directed = false)
        : matrix_(nullptr), vertex_count_(vertex_count), edge_count_(0), directed_(directed) {
        if (vertex_count_ < 0) {
            throw std::invalid_argument("顶点数不能为负数");
        }
        allocate_matrix(vertex_count_);
    }

    /** @brief 拷贝构造函数。 @param other 被拷贝对象。 @return 无。 @complexity O(V^2) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    GraphMatrix(const GraphMatrix& other)
        : matrix_(nullptr), vertex_count_(other.vertex_count_), edge_count_(other.edge_count_), directed_(other.directed_) {
        allocate_matrix(vertex_count_);
        for (int i = 0; i < vertex_count_; ++i) {
            for (int j = 0; j < vertex_count_; ++j) {
                matrix_[i][j] = other.matrix_[i][j];
            }
        }
    }

    /** @brief 移动构造函数。 @param other 即将被移动的对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    GraphMatrix(GraphMatrix&& other) noexcept
        : matrix_(other.matrix_), vertex_count_(other.vertex_count_), edge_count_(other.edge_count_), directed_(other.directed_) {
        other.matrix_ = nullptr;
        other.vertex_count_ = 0;
        other.edge_count_ = 0;
        other.directed_ = false;
    }

    /** @brief 拷贝赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(V^2) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    GraphMatrix& operator=(const GraphMatrix& other) {
        if (this == &other) {
            return *this;
        }
        GraphMatrix temp(other);
        swap(temp);
        return *this;
    }

    /** @brief 移动赋值运算符。 @param other 赋值来源对象。 @return 当前对象引用。 @complexity O(1) @throws 不抛出异常。 */
    GraphMatrix& operator=(GraphMatrix&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        release_matrix();
        matrix_ = other.matrix_;
        vertex_count_ = other.vertex_count_;
        edge_count_ = other.edge_count_;
        directed_ = other.directed_;

        other.matrix_ = nullptr;
        other.vertex_count_ = 0;
        other.edge_count_ = 0;
        other.directed_ = false;
        return *this;
    }

    /** @brief 析构函数。 @param 无。 @return 无。 @complexity O(V) @throws 不抛出异常。 */
    ~GraphMatrix() { release_matrix(); }

    /** @brief 添加一条边。 @param from 起点。 @param to 终点。 @param weight 边权。 @return 若新建成功返回 true，若原边已存在则返回 false。 @complexity O(1) @throws 若顶点非法或权值非正则抛出异常。 */
    bool add_edge(int from, int to, int weight = 1) {
        validate_vertex(from);
        validate_vertex(to);
        if (weight <= 0) {
            throw std::invalid_argument("边权必须为正数");
        }

        if (matrix_[from][to] != 0) {
            // 边界情况：边已存在时不重复计数。
            return false;
        }

        matrix_[from][to] = weight;
        if (!directed_) {
            // 关键步骤：无向图需要镜像写入对称位置。
            matrix_[to][from] = weight;
        }
        ++edge_count_;
        // 时间复杂度：O(1)，因为邻接矩阵支持直接定位边。
        return true;
    }

    /** @brief 删除一条边。 @param from 起点。 @param to 终点。 @return 若删除成功返回 true，否则返回 false。 @complexity O(1) @throws 若顶点非法则抛出异常。 */
    bool remove_edge(int from, int to) {
        validate_vertex(from);
        validate_vertex(to);
        if (matrix_[from][to] == 0) {
            return false;
        }

        matrix_[from][to] = 0;
        if (!directed_) {
            matrix_[to][from] = 0;
        }
        --edge_count_;
        return true;
    }

    /** @brief 判断边是否存在。 @param from 起点。 @param to 终点。 @return 存在返回 true，否则返回 false。 @complexity O(1) @throws 若顶点非法则抛出异常。 */
    bool has_edge(int from, int to) const {
        validate_vertex(from);
        validate_vertex(to);
        return matrix_[from][to] != 0;
    }

    /** @brief 获取边权。 @param from 起点。 @param to 终点。 @return 边权。 @complexity O(1) @throws 若边不存在或顶点非法则抛出异常。 */
    int edge_weight(int from, int to) const {
        validate_vertex(from);
        validate_vertex(to);
        if (matrix_[from][to] == 0) {
            throw std::out_of_range("目标边不存在");
        }
        return matrix_[from][to];
    }

    /** @brief 获取某顶点的邻接点。 @param vertex 顶点编号。 @return 邻接点数组。 @complexity O(V) @throws 若顶点非法则抛出异常。 */
    std::vector<int> neighbors(int vertex) const {
        validate_vertex(vertex);
        std::vector<int> result;
        for (int col = 0; col < vertex_count_; ++col) {
            if (matrix_[vertex][col] != 0) {
                result.push_back(col);
            }
        }
        return result;
    }

    /** @brief 对图做 BFS 遍历。 @param start 起始顶点。 @return 遍历顺序。 @complexity O(V^2) @throws 若顶点非法则抛出异常。 */
    std::vector<int> bfs(int start) const {
        validate_vertex(start);
        std::vector<int> order;
        std::vector<bool> visited(static_cast<std::size_t>(vertex_count_), false);
        std::queue<int> q;

        visited[static_cast<std::size_t>(start)] = true;
        q.push(start);

        while (!q.empty()) {
            const int vertex = q.front();
            q.pop();
            order.push_back(vertex);

            // 关键步骤：邻接矩阵下访问某顶点的所有出边，需要扫描整行。
            for (int next = 0; next < vertex_count_; ++next) {
                if (matrix_[vertex][next] != 0 && !visited[static_cast<std::size_t>(next)]) {
                    visited[static_cast<std::size_t>(next)] = true;
                    q.push(next);
                }
            }
        }

        return order;
    }

    /** @brief 清空所有边。 @param 无。 @return 无。 @complexity O(V^2) @throws 不抛出异常。 */
    void clear() noexcept {
        for (int i = 0; i < vertex_count_; ++i) {
            for (int j = 0; j < vertex_count_; ++j) {
                matrix_[i][j] = 0;
            }
        }
        edge_count_ = 0;
    }

    /** @brief 获取顶点数。 @param 无。 @return 顶点数。 @complexity O(1) @throws 不抛出异常。 */
    int vertex_count() const noexcept { return vertex_count_; }

    /** @brief 获取边数。 @param 无。 @return 边数。 @complexity O(1) @throws 不抛出异常。 */
    int edge_count() const noexcept { return edge_count_; }

    /** @brief 判断是否为空图。 @param 无。 @return 若没有边返回 true，否则返回 false。 @complexity O(1) @throws 不抛出异常。 */
    bool empty() const noexcept { return edge_count_ == 0; }

    /** @brief 判断是否为有向图。 @param 无。 @return 有向图返回 true，否则 false。 @complexity O(1) @throws 不抛出异常。 */
    bool directed() const noexcept { return directed_; }

    /** @brief 生成图的矩阵字符串。 @param 无。 @return 矩阵文本。 @complexity O(V^2) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    std::string to_string() const {
        std::ostringstream out;
        out << "    ";
        for (int j = 0; j < vertex_count_; ++j) {
            out << std::setw(3) << j;
        }
        out << '\n';

        for (int i = 0; i < vertex_count_; ++i) {
            out << std::setw(3) << i << " ";
            for (int j = 0; j < vertex_count_; ++j) {
                out << std::setw(3) << matrix_[i][j];
            }
            if (i + 1 < vertex_count_) {
                out << '\n';
            }
        }
        return out.str();
    }

    /** @brief 输出图信息。 @param label 输出标签。 @return 无。 @complexity O(V^2) @throws 可能因流输出失败抛出 std::ios_base::failure。 */
    void print_graph(const std::string& label = "邻接矩阵图") const {
        std::cout << label << " [vertices=" << vertex_count_ << ", edges=" << edge_count_
                  << ", directed=" << (directed_ ? "true" : "false") << "]\n";
        std::cout << to_string() << "\n";
    }

private:
    int** matrix_;
    int vertex_count_;
    int edge_count_;
    bool directed_;

    /** @brief 分配矩阵空间。 @param vertex_count 顶点数。 @return 无。 @complexity O(V^2) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
    void allocate_matrix(int vertex_count) {
        if (vertex_count == 0) {
            matrix_ = nullptr;
            return;
        }
        matrix_ = new int*[vertex_count];
        for (int i = 0; i < vertex_count; ++i) {
            matrix_[i] = new int[vertex_count]{};
        }
    }

    /** @brief 释放矩阵空间。 @param 无。 @return 无。 @complexity O(V) @throws 不抛出异常。 */
    void release_matrix() noexcept {
        if (matrix_ == nullptr) {
            return;
        }
        for (int i = 0; i < vertex_count_; ++i) {
            delete[] matrix_[i];
        }
        delete[] matrix_;
        matrix_ = nullptr;
    }

    /** @brief 校验顶点编号。 @param vertex 顶点编号。 @return 无。 @complexity O(1) @throws 若顶点越界则抛出 std::out_of_range。 */
    void validate_vertex(int vertex) const {
        if (vertex < 0 || vertex >= vertex_count_) {
            throw std::out_of_range("顶点编号越界");
        }
    }

    /** @brief 交换内部状态。 @param other 另一个图对象。 @return 无。 @complexity O(1) @throws 不抛出异常。 */
    void swap(GraphMatrix& other) noexcept {
        std::swap(matrix_, other.matrix_);
        std::swap(vertex_count_, other.vertex_count_);
        std::swap(edge_count_, other.edge_count_);
        std::swap(directed_, other.directed_);
    }
};

/** @brief 将整数序列格式化输出。 @param values 序列。 @return 格式化字符串。 @complexity O(n) @throws 可能因内存分配失败抛出 std::bad_alloc。 */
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

/** @brief 运行正常测试。 @param 无。 @return 无。 @complexity O(V^2) @throws 传播内部异常。 */
void run_normal_tests() {
    std::cout << "\n[正常测试] 建图、查询、删除、BFS、拷贝与移动\n";
    GraphMatrix graph(5, false);
    graph.add_edge(0, 1, 2);
    graph.add_edge(0, 2, 5);
    graph.add_edge(1, 3, 1);
    graph.add_edge(2, 4, 3);
    graph.print_graph("初始邻接矩阵图");
    std::cout << "0 的邻接点：" << vector_to_string(graph.neighbors(0)) << "\n";
    std::cout << "从 0 开始 BFS：" << vector_to_string(graph.bfs(0)) << "\n";
    std::cout << "删除边 (0,2)：" << (graph.remove_edge(0, 2) ? "成功" : "失败") << "\n";
    graph.print_graph("删除后的邻接矩阵图");

    GraphMatrix copied = graph;
    copied.add_edge(3, 4, 7);
    copied.print_graph("副本图新增边后的状态");
    graph.print_graph("原图应保持不变");

    GraphMatrix moved = std::move(copied);
    moved.print_graph("移动构造后的图");
}

/** @brief 运行边界测试。 @param 无。 @return 无。 @complexity O(V^2) @throws 传播内部异常。 */
void run_boundary_tests() {
    std::cout << "\n[边界测试] 空图、重复加边、无边删除、clear 后复用\n";
    GraphMatrix graph(3, true);
    std::cout << "新图是否为空：" << (graph.empty() ? "是" : "否") << "\n";
    std::cout << "添加边 (0,1)：" << (graph.add_edge(0, 1, 4) ? "成功" : "失败") << "\n";
    std::cout << "重复添加边 (0,1)：" << (graph.add_edge(0, 1, 6) ? "成功" : "失败") << "\n";
    std::cout << "删除不存在边 (2,1)：" << (graph.remove_edge(2, 1) ? "成功" : "失败") << "\n";
    graph.clear();
    std::cout << "clear 后是否为空：" << (graph.empty() ? "是" : "否") << "\n";
    graph.add_edge(2, 0, 9);
    graph.print_graph("clear 后重新加边的图");
}

/** @brief 运行异常测试。 @param 无。 @return 无。 @complexity O(1) @throws 不主动抛出，内部异常被捕获。 */
void run_exception_tests() {
    std::cout << "\n[异常测试] 顶点越界与非法边权\n";
    try {
        GraphMatrix graph(4);
        graph.add_edge(0, 4, 1);
    } catch (const std::exception& e) {
        std::cout << "捕获到顶点异常：" << e.what() << "\n";
    }

    try {
        GraphMatrix graph(4);
        graph.add_edge(1, 2, 0);
    } catch (const std::exception& e) {
        std::cout << "捕获到边权异常：" << e.what() << "\n";
    }
}

/** @brief 程序入口。 @param 无。 @return 成功返回 0。 @complexity O(V^2) @throws 不主动抛出异常。 */
int main() {
    std::cout << "===== 邻接矩阵图参考实现测试开始 =====\n";
    run_normal_tests();
    run_boundary_tests();
    run_exception_tests();
    std::cout << "===== 邻接矩阵图参考实现测试结束 =====\n";
    return 0;
}