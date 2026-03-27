# 01 Boggle Solver / 设计文档

## 1. 项目简介

`01_boggle` 是一个经典 CS106B 风格项目：给定一个字母网格（默认 4x4，但支持自定义大小），在网格中通过 **相邻格连线** 拼出合法英文单词，并统计所有找到的单词、路径和得分。

项目要解决的问题：

- 如何在二维网格中做系统搜索？
- 如何避免枚举所有字符串造成指数级爆炸？
- 如何让“回溯 + 字典树剪枝”真正落地成工程代码？
- 如何把算法执行结果做成用户可观察的交互式终端程序？

它综合了四门课程中的以下能力：

- **SJTU C++**：类设计、字符串处理、函数分解、异常处理、文件 I/O
- **SJTU 数据结构**：Trie（字典树）、复杂度分析、图/网格邻接关系
- **CS106L**：RAII、标准容器、const correctness、现代 C++17 风格
- **CS106B**：DFS、回溯、递归剪枝、状态空间搜索

---

## 2. 架构图（ASCII）

```text
+-------------------+
|      main.cpp     |
|  CLI / demo loop  |
+---------+---------+
          |
          v
+-------------------+        +-------------------+
|   BoggleSolver    |<------>|      Lexicon      |
| solve() / score() |        | Trie dictionary   |
+----+----------+---+        +---------+---------+
     |          |                      |
     | uses     | queries              | owns
     v          v                      v
+---------+   +------------------+   TrieNode
|  Board  |   | SearchState      |   prefix / word lookup
| grid    |   | visited/path/... |
+----+----+   +------------------+
     |
     | provides adjacency / char access
     v
  2D coordinates
```

### 数据流向

```text
dictionary.txt --> Lexicon::loadFromFile()
user grid input --> Board
Board + Lexicon --> BoggleSolver::solve()
DFS traversal --> valid words + highlighted paths + score summary
```

---

## 3. 核心数据结构选型

### 3.1 `Board`：`std::vector<std::vector<char>>`

**原因**：

- 支持动态大小，不局限于 4x4
- 下标访问直观，适合二维网格搜索
- 与 `visited` 布尔矩阵形状一致，便于同步管理

**复杂度**：

- 访问单元格：`O(1)`
- 获取邻居：最多 8 个方向，`O(1)`
- 空间：`O(R * C)`

### 3.2 `Lexicon`：Trie / 字典树

**原因**：

- Boggle 搜索的关键不只是“这个词是否存在”，更重要的是“当前前缀是否可能扩展成合法单词”
- 如果只用 `unordered_set<string>`，整词查找快，但前缀剪枝效率差
- Trie 支持：
  - `contains(word)`
  - `containsPrefix(prefix)`

**复杂度**：

- 插入单词：`O(L)`
- 查询单词：`O(L)`
- 查询前缀：`O(L)`
- 空间：`O(total_characters_in_dictionary)`

### 3.3 搜索状态：`visited` + `currentPath` + `currentWord`

**原因**：

- `visited` 用于保证同一格在一条路径中最多使用一次
- `currentPath` 保存坐标轨迹，用于最终高亮显示
- `currentWord` 保存当前前缀，方便 Trie 查询与结果收集

**复杂度**：

- 单步追加/回退：均摊 `O(1)`
- 路径长度上界：`O(R * C)`

### 3.4 结果集合：`std::map<std::string, std::vector<Position>>`

**原因**：

- 自动按单词字典序输出，终端展示更友好
- 每个单词只保留一条代表路径，避免重复输出
- 比 `unordered_map` 更适合最终展示层

**复杂度**：

- 插入新单词：`O(log W)`，`W` 为找到的单词数
- 遍历输出：`O(W)`

---

## 4. 设计决策说明

### 决策 1：为什么把词典实现单独抽成 `Lexicon`？

因为词典不仅是“数据”，还是搜索剪枝的核心逻辑。如果把 Trie 细节直接写在 `BoggleSolver` 里，会导致：

- 搜索逻辑与存储逻辑耦合
- 后续无法轻易替换为 DAWG / 压缩 Trie / hash + prefix cache
- 文档结构不清晰

因此将词典抽象为独立类：`Lexicon` 负责“语言知识”，`BoggleSolver` 负责“搜索策略”。

### 决策 2：为什么 `Board` 不直接暴露底层 grid 引用？

为了保持边界校验、大小信息和邻居枚举逻辑集中在 `Board` 中。外部只通过：

- `at(row, col)`
- `neighbors(row, col)`
- `rows()` / `cols()`

来访问网格，避免重复写边界判断。

### 决策 3：为什么搜索时使用递归 DFS 而不是显式栈？

因为 Boggle 是典型的 **choose → explore → unchoose** 模式：

- choose: 选一个格子
- explore: 递归探索八个方向
- unchoose: 回退路径与访问标记

递归写法更符合问题结构，代码更紧凑、更易读。若后续需要极大网格或协程化搜索，再考虑显式栈版本。

### 决策 4：为什么结果只保留一条路径，而不是所有路径？

因为工程目标是教学与演示，而不是穷尽所有成词方式。

- 保留所有路径会显著增加内存开销
- 多数用户更关心“这个词能不能找到”而不是“有多少条等价路径”
- 保留第一条路径足以用于彩色高亮展示

### 决策 5：计分为何采用 Boggle 常见规则？

采用标准近似规则：

- 长度 `< 3`：0 分
- 3-4：1 分
- 5：2 分
- 6：3 分
- 7：5 分
- `>= 8`：11 分

这样能让项目更接近经典 Boggle 作业，也方便用户熟悉真实玩法。

---

## 5. 与四门课的知识映射表

| 知识点 | 来源课程 | 对应章节 |
|---|---|---|
| 字符串、函数分解、类封装 | SJTU C++ | `notes/01_cpp_basics/02_functions.md`、`05_oop_basics.md` |
| 文件读取、异常处理 | SJTU C++ | `notes/01_cpp_basics/08_file_io_exceptions.md` |
| 复杂度分析 | SJTU 数据结构 | `notes/02_data_structures/01_complexity_analysis.md` |
| 图/网格邻接、DFS 视角 | SJTU 数据结构 | `notes/02_data_structures/08_graphs.md` |
| Trie / 前缀树 | SJTU 数据结构 | `notes/02_data_structures/09_advanced_structures.md` |
| 标准容器、RAII、现代接口 | CS106L | `notes/03_cs106L/03_stl_containers.md`、`08_raii_smart_pointers.md` |
| 回溯模板 choose-explore-unchoose | CS106B | `notes/04_cs106B/02_recursion_advanced.md` |
| 状态空间搜索 / 图搜索抽象 | CS106B | `notes/04_cs106B/05_graph_theory.md` |

---

## 6. 复杂度总览

设：

- 网格大小为 `R x C`
- 总格子数 `N = R * C`
- 字典单词平均长度为 `L`

### 构建阶段

- 读取词典并构建 Trie：`O(total_dictionary_characters)`

### 搜索阶段

最坏情况下，DFS 分支数接近 8，理论上仍可能很大；但由于 Trie 前缀剪枝，大量无效分支会在高层被截断。

- 理论最坏上界：接近 `O(N * 8^N)`（极宽松上界）
- 实际运行表现：通常远低于暴力枚举，取决于字典前缀分布

### 空间复杂度

- Trie：`O(total_dictionary_characters)`
- 访问标记：`O(N)`
- 路径 / 当前单词：`O(N)`
- 结果集：`O(number_of_found_words * average_word_length)`

---

## 7. 工程实现原则

1. **所有权清晰**：Trie 结点使用 `std::unique_ptr` 管理
2. **接口尽量 const-correct**：只读操作标注 `const`
3. **边界前置检查**：非法坐标、空词典、空棋盘都要显式处理
4. **错误要可解释**：文件打不开、输入格式错误时给出具体提示
5. **交互要可观察**：终端不仅输出单词，还要输出路径与彩色高亮网格