# C++ Projects / 工程项目总览

本目录用于把 `notes/` 中已经掌握的知识点，进一步落到 **可运行、可扩展、可测试** 的工程项目中。整体设计遵循四条主线：

1. **从知识点到系统**：不再只看单一算法，而是学习模块划分、接口设计、错误处理与构建方式。
2. **从题解到产品化 demo**：每个项目都提供交互式 `main.cpp`、独立 `CMakeLists.txt`、可编译代码与扩展方向。
3. **从单课知识到四课融合**：SJTU C++ / SJTU 数据结构 / CS106L / CS106B 的内容统一映射到真实工程任务。
4. **从能写到写得稳**：强调 RAII、异常安全、复杂度意识、边界处理和现代 C++17 风格。

---

## 1. 项目总览表

| # | 项目名 | 难度 | 核心知识点 | 对应课程章节 | 预计完成时间 |
|---|---|---|---|---|---|
| 01 | Boggle Solver | ★★★☆☆ | DFS、回溯、Trie、递归剪枝、二维网格搜索 | `04_cs106B/02_recursion_advanced.md`、`02_data_structures/09_advanced_structures.md`、`02_data_structures/08_graphs.md` | 1-2 天 |
| 02 | Huffman Encoder | ★★★★☆ | 优先队列、二叉树、贪心、位操作、文件 I/O | `02_data_structures/05_heap_priority_queue.md`、`04_cs106B/07_algorithm_design.md`、`01_cpp_basics/08_file_io_exceptions.md` | 2-3 天 |
| 03 | Pathfinder | ★★★★☆ | 图、Dijkstra、A*、启发式函数、性能统计 | `02_data_structures/08_graphs.md`、`04_cs106B/05_graph_theory.md` | 2-3 天 |
| 04 | Vector + HashMap | ★★★★★ | 模板、迭代器、RAII、move semantics、哈希设计 | `01_cpp_basics/07_templates.md`、`03_cs106L/05_templates_generic.md`、`03_cs106L/07_move_semantics_rvalue.md`、`02_data_structures/07_hash_tables.md` | 3-5 天 |
| 05 | Thread Safe Queue | ★★★★☆ | mutex、condition_variable、RAII、并发模型 | `03_cs106L/08_raii_smart_pointers.md`、现代 C++ 并发补充 | 2 天 |
| 06 | Mini STL | ★★★★★ | 泛型容器、迭代器模式、内存管理、运算符重载 | `03_cs106L/03_stl_containers.md`、`03_cs106L/04_iterators_algorithms.md`、`03_cs106L/05_templates_generic.md` | 5-7 天 |
| 07 | Algorithm Visualizer | ★★★★☆ | 排序、图算法、ANSI 控制、回调、状态可视化 | `04_cs106B/03_sorting_searching.md`、`04_cs106B/05_graph_theory.md`、`03_cs106L/06_lambda_functional.md` | 2-4 天 |
| 08 | Mini Filesystem | ★★★★★ | 树结构、组合模式、递归、序列化、异常处理 | `02_data_structures/04_trees_bst.md`、`01_cpp_basics/08_file_io_exceptions.md`、`03_cs106L/08_raii_smart_pointers.md` | 3-5 天 |
| 09 | HTTP Client | ★★★★★ | socket、HTTP 解析、状态机、超时、重定向 | `01_cpp_basics/08_file_io_exceptions.md`、字符串处理、工程异常处理扩展 | 3-5 天 |

> 难度说明：
> - ★★☆~★★★：更偏“经典算法项目化”
> - ★★★★：开始明显涉及工程结构、模块协作、I/O 与性能观测
> - ★★★★★：接近“小型库 / 小型系统”级别实现

---

## 2. 推荐学习顺序和理由

推荐按目录顺序推进，不建议跳跃式学习。

### 第一梯队：先把经典算法项目真正做出来

1. **01_boggle**  
   这是最适合作为工程项目起点的回溯题。问题本身直观，但完整实现会逼你处理：二维边界、访问标记、Trie 剪枝、词典加载、路径可视化、计分规则。

2. **02_huffman_encoder**  
   从搜索问题过渡到“数据压缩系统”，引入优先队列、树构建、位级 I/O、编码表设计，第一次明显接触“算法 + 文件格式”的组合。

3. **03_pathfinder**  
   把图算法从课本题升级为可观察、可对比、可动画展示的系统，重点学习算法行为差异与性能分析。

### 第二梯队：手写容器与工程基础设施

4. **04_vector_hashmap**  
   正面进入容器内部实现，开始理解 `std::vector` / `std::unordered_map` 背后的真实代价与设计难点。

5. **05_thread_safe_queue**  
   体量较小，但含金量很高。它会把 RAII、锁、条件变量、移动语义和并发边界情况结合起来。

6. **06_mini_stl**  
   是前两个工程基础项目的综合升级版：如果 04 和 05 做扎实，06 的抽象成本会低很多。

### 第三梯队：做“能展示给别人看”的系统

7. **07_algorithm_visualizer**  
   强调算法与界面的衔接，学习如何把状态变化映射到终端动画。

8. **08_mini_filesystem**  
   进入真正的小系统设计，重点是树状对象模型、shell 命令语义、持久化和异常处理。

9. **09_http_client**  
   最后做网络项目最合适，因为它需要你前面已经具备字符串解析、I/O、错误处理、状态建模和系统接口理解能力。

---

## 3. 环境配置说明

### 编译环境

- **C++ 标准**：C++17
- **构建工具**：CMake 3.16+
- **推荐编译器**：
  - Windows: MSVC / MinGW g++
  - Linux/macOS: g++ / clang++

### 通用构建命令

在任意项目目录下执行：

```bash
cmake -S . -B build
cmake --build build
```

运行可执行文件：

```bash
./build/<target_name>
```

Windows 下常见形式：

```bash
cmake -S . -B build
cmake --build build --config Release
build\Release\<target_name>.exe
```

### 统一工程规范

- 头文件与实现文件分离：`.h` + `.cpp`
- 优先使用标准库容器与 RAII
- 出错时：**检查输入 → 抛出/捕获异常 → 给出明确错误提示**
- 所有项目默认提供交互式 `main.cpp`
- 所有项目默认提供可扩展方向与阶段式 TODO 指南

---

## 4. 各项目与 `notes/` 的映射关系

下面给出项目到讲义章节的核心映射，用于“做项目时回看理论”。

| 项目 | 核心映射章节 |
|---|---|
| 01_boggle | `notes/04_cs106B/02_recursion_advanced.md`、`notes/02_data_structures/09_advanced_structures.md`、`notes/02_data_structures/08_graphs.md`、`notes/03_cs106L/08_raii_smart_pointers.md` |
| 02_huffman_encoder | `notes/02_data_structures/05_heap_priority_queue.md`、`notes/02_data_structures/04_trees_bst.md`、`notes/01_cpp_basics/08_file_io_exceptions.md`、`notes/04_cs106B/07_algorithm_design.md` |
| 03_pathfinder | `notes/02_data_structures/08_graphs.md`、`notes/04_cs106B/05_graph_theory.md`、`notes/02_data_structures/01_complexity_analysis.md` |
| 04_vector_hashmap | `notes/01_cpp_basics/07_templates.md`、`notes/03_cs106L/03_stl_containers.md`、`notes/03_cs106L/04_iterators_algorithms.md`、`notes/03_cs106L/07_move_semantics_rvalue.md`、`notes/02_data_structures/07_hash_tables.md` |
| 05_thread_safe_queue | `notes/03_cs106L/08_raii_smart_pointers.md`、`notes/03_cs106L/02_modern_cpp_types.md`、并发补充资料 |
| 06_mini_stl | `notes/03_cs106L/03_stl_containers.md`、`notes/03_cs106L/04_iterators_algorithms.md`、`notes/03_cs106L/05_templates_generic.md`、`notes/03_cs106L/07_move_semantics_rvalue.md` |
| 07_algorithm_visualizer | `notes/04_cs106B/03_sorting_searching.md`、`notes/04_cs106B/05_graph_theory.md`、`notes/03_cs106L/06_lambda_functional.md` |
| 08_mini_filesystem | `notes/02_data_structures/04_trees_bst.md`、`notes/01_cpp_basics/05_oop_basics.md`、`notes/01_cpp_basics/08_file_io_exceptions.md`、`notes/03_cs106L/08_raii_smart_pointers.md` |
| 09_http_client | `notes/01_cpp_basics/08_file_io_exceptions.md`、`notes/03_cs106L/01_streams_io.md`、字符串解析相关章节 |

---

## 5. 使用建议 / How to use these projects

建议每个项目都按下面顺序学习：

1. 先读 `DESIGN.md`，理解为什么这样拆模块；
2. 再看 `TODO_GUIDE.md`，按阶段自己手写；
3. 遇到卡点时回查 `notes/` 对应章节；
4. 最后对照完整实现，重点分析：
   - 数据结构为何这样选
   - 异常与边界如何处理
   - 性能瓶颈在哪里
   - 如果继续扩展，接口还能否支撑

如果你的目标不是“看懂代码”，而是“具备独立做 C++ 项目的能力”，那么最重要的不是一次性读完，而是：

- **先自己做一版**
- **再对照设计文档和参考实现重构**
- **最后补测试、补性能分析、补扩展功能**

这也是本目录存在的真正目的。