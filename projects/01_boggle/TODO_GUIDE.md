# 01 Boggle Solver / TODO Guide

本指南按五个阶段带你从零实现完整项目。每个阶段只给 **接口与方向**，不直接给实现。推荐你先自己动手，再对照完整代码。

---

## Phase 1：搭建基础数据结构

### 本阶段目标

- 实现可表示任意大小网格的 `Board`
- 实现 `Lexicon` 的基本 Trie 骨架
- 定义搜索所需基础类型（坐标、路径、结果项）

### 需要实现的函数签名（只给接口，不给实现）

```cpp
// Board.h
struct Position {
    int row;
    int col;
};

class Board {
public:
    Board() = default;
    explicit Board(const std::vector<std::string>& rows);

    void loadFromRows(const std::vector<std::string>& rows);
    bool inBounds(int row, int col) const;
    char at(int row, int col) const;
    int rows() const;
    int cols() const;
    std::vector<Position> neighbors(int row, int col) const;
    std::string toString() const;
};

// Lexicon.h
class Lexicon {
public:
    void insert(const std::string& word);
    void loadFromFile(const std::string& filename);
    bool contains(const std::string& word) const;
    bool containsPrefix(const std::string& prefix) const;
    std::size_t wordCount() const;
};
```

### 关键提示（指向 `notes/` 对应章节）

- 回顾 Trie：`notes/02_data_structures/09_advanced_structures.md`
- 回顾二维网格 / DFS 邻接思想：`notes/02_data_structures/08_graphs.md`
- 回顾类封装与异常：`notes/01_cpp_basics/05_oop_basics.md`、`08_file_io_exceptions.md`

### 本阶段完成后如何验证正确性

- 用 4x4 输入创建 `Board`，检查 `rows()` / `cols()` 返回值
- 检查角点、边点、中心点的 `neighbors()` 数量是否分别合理
- 插入 `cat, car, dog` 后验证：
  - `contains("cat") == true`
  - `containsPrefix("ca") == true`
  - `contains("ca") == false`

---

## Phase 2：实现核心算法

### 本阶段目标

- 完成 Boggle 的 DFS + 回溯搜索
- 支持前缀剪枝
- 记录找到的单词与对应路径

### 需要实现的函数签名（只给接口，不给实现）

```cpp
// BoggleSolver.h
struct FoundWord {
    std::string word;
    std::vector<Position> path;
    int score;
};

class BoggleSolver {
public:
    explicit BoggleSolver(std::shared_ptr<Lexicon> lexicon);

    std::vector<FoundWord> solve(const Board& board, int minWordLength = 3) const;
    int scoreWord(const std::string& word) const;

private:
    void dfs(const Board& board,
             int row,
             int col,
             int minWordLength,
             std::vector<std::vector<bool>>& visited,
             std::string& current,
             std::vector<Position>& path,
             std::map<std::string, std::vector<Position>>& found) const;
};
```

### 关键提示

- 回顾 choose / explore / unchoose：`notes/04_cs106B/02_recursion_advanced.md`
- 回顾 DFS 的 `visited` 思路：`notes/04_cs106B/05_graph_theory.md`

### 本阶段完成后如何验证正确性

- 使用小网格和小词典人工构造测试
- 确认同一格不会在同一路径中重复使用
- 确认前缀不存在时搜索会立即返回
- 输出找到的单词列表并人工核验几个样例

---

## Phase 3：添加错误处理与边界情况

### 本阶段目标

- 处理空棋盘、非法输入、空词典、非字母字符等异常情况
- 为 main 提供友好的错误提示
- 保证所有接口在边界输入下行为清晰

### 需要实现的函数签名（只给接口，不给实现）

```cpp
// Board.h
void validateOrThrow() const;

// Lexicon.h
static std::string normalizeWord(const std::string& word);

// BoggleSolver.h
void ensureReady(const Board& board) const;
```

### 关键提示

- 回顾异常传播与文件错误：`notes/01_cpp_basics/08_file_io_exceptions.md`
- 回顾 RAII 和资源生命周期：`notes/03_cs106L/08_raii_smart_pointers.md`

### 本阶段完成后如何验证正确性

- 输入非矩形网格，应抛出错误
- 词典文件不存在，应提示路径问题
- 输入空行或非法字符，应拒绝继续
- 网格为 1x1 / 2x2 时程序不应崩溃

---

## Phase 4：性能优化

### 本阶段目标

- 减少字符串与路径拷贝
- 使用前缀剪枝显著压缩搜索树
- 输出基础性能统计（搜索节点数、耗时、剪枝次数）

### 需要实现的函数签名（只给接口，不给实现）

```cpp
struct SolverStats {
    std::size_t expandedNodes;
    std::size_t prunedBranches;
    std::size_t foundWords;
    long long elapsedMicroseconds;
};

class BoggleSolver {
public:
    SolverStats lastStats() const;
};
```

### 关键提示

- 回顾复杂度分析：`notes/02_data_structures/01_complexity_analysis.md`
- 回顾现代 C++ 中避免不必要拷贝：`notes/03_cs106L/07_move_semantics_rvalue.md`

### 本阶段完成后如何验证正确性

- 对比开启/关闭前缀剪枝的节点访问量
- 在 4x4 与 5x5 网格上比较耗时变化
- 检查结果正确性不因优化而变化

---

## Phase 5：扩展功能

### 本阶段目标

- 增加终端彩色高亮路径显示
- 支持用户交互输入网格
- 支持按得分排序 / 查看单词详情 / 过滤最短长度

### 需要实现的函数签名（只给接口，不给实现）

```cpp
// Board.h
std::string renderWithPath(const std::vector<Position>& path) const;

// main.cpp helper
Board readBoardFromUser();
void showFoundWords(const Board& board, const std::vector<FoundWord>& words);
void interactiveLoop();
```

### 关键提示

- 回顾标准库容器与字符串处理：`notes/03_cs106L/03_stl_containers.md`
- 回顾函数式拆分与模块化：`notes/01_cpp_basics/02_functions.md`

### 本阶段完成后如何验证正确性

- 在终端查看高亮路径是否和输出坐标一致
- 连续多轮运行不应出现状态污染
- 修改最短词长后结果数量与得分应变化合理