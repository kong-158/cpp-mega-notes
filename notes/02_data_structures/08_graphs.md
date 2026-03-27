# 08 Graphs：图、存储结构、遍历与经典算法基础

> 对应教材主线：图的基本概念、邻接矩阵、邻接表、DFS、BFS、连通性、最小生成树、最短路径、拓扑排序等基础思想。  
> 本节目标：理解图相对树的“任意关系”表达能力，掌握两大存储结构及遍历算法，并建立图算法的整体认知地图。

---

## 模块一：正文讲解

树适合描述层次关系，但现实中的很多关系不是严格层级，而是“任意两点之间都可能有关联”。城市交通网络、社交关系、课程先修关系、网页链接，都更适合用 **graph** 表示。教材会把图作为数据结构课程的重头戏，因为它不只是一个结构，更是大量算法问题的统一模型。

### 1. 图的基本定义

图由顶点集合 `V` 与边集合 `E` 组成，记为 `G = (V, E)`。若边有方向，则是有向图（directed graph）；无方向则是无向图（undirected graph）。若边带权值，则是网（weighted graph）。

#### ASCII 图示：无向图

```text
   A ----- B
   | \     |
   |  \    |
   C ----- D
```

#### ASCII 图示：有向图

```text
A ---> B ---> D
|      ^
v      |
C -----+
```

常见术语：

- degree：无向图中与某顶点关联的边数  
- indegree / outdegree：有向图入度 / 出度  
- path：路径  
- cycle：回路  
- connected graph：连通图  
- connected component：连通分量  

### 2. 邻接矩阵

邻接矩阵用一个 `n x n` 的二维数组表示边关系。若顶点 `i` 与 `j` 有边，则 `matrix[i][j] = 1`（或权值），否则为 `0`（或无穷大）。

```cpp
#include <iostream>
using namespace std;

const int MAXV = 10;

class GraphMatrix {
private:
    int adj[MAXV][MAXV];
    int n;

public:
    GraphMatrix(int vertices) : n(vertices) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                adj[i][j] = 0;
            }
        }
    }

    void addEdge(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;   // 无向图
    }
};
```

#### 代码解析

邻接矩阵最大优点是：判断一条边是否存在非常快，只需 `O(1)` 访问数组。缺点是空间复杂度为 `O(n^2)`，对稀疏图浪费明显。

### 3. 邻接表

邻接表为每个顶点维护一个链表（或动态数组），记录与它相邻的顶点。对于稀疏图更节省空间。

#### ASCII 图示：邻接表

```text
0: 1 -> 2
1: 0 -> 3
2: 0 -> 3
3: 1 -> 2
```

```cpp
#include <iostream>
#include <vector>
using namespace std;

class GraphList {
private:
    int n;
    vector<vector<int>> adj;

public:
    GraphList(int vertices) : n(vertices), adj(vertices) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);   // 无向图
    }

    const vector<int>& neighbors(int u) const {
        return adj[u];
    }
};
```

#### 代码解析

邻接表空间复杂度约为 `O(V + E)`，遍历某个顶点的邻接点也更自然。但若要判断任意两点是否有边，往往不如邻接矩阵直接。

### 4. DFS：深度优先搜索

DFS（Depth-First Search）沿一条路径尽量往深处走，走不动再回溯。它可以递归实现，也可用栈实现。

```cpp
#include <iostream>
#include <vector>
using namespace std;

void dfs(int u, const vector<vector<int>>& adj, vector<bool>& visited) {
    visited[u] = true;
    cout << u << " ";

    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs(v, adj, visited);
        }
    }
}
```

#### 代码解析

DFS 的递归本质与树遍历很像，只是图可能有环，所以一定要有 `visited` 数组，否则会无限循环。

### 5. BFS：广度优先搜索

BFS（Breadth-First Search）从起点开始按“层”向外扩展，因此使用 queue。

```cpp
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

void bfs(int start, const vector<vector<int>>& adj) {
    vector<bool> visited(adj.size(), false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << u << " ";

        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
}
```

#### ASCII 图示：BFS 分层

```text
起点 0
第0层：0
第1层：1, 2
第2层：3, 4, 5
```

#### 代码解析

BFS 的最大意义之一是：在无权图中，它找到的是从起点到其他点的最少边数路径。

### 6. DFS 与 BFS 的复杂度

若用邻接表表示图，DFS 和 BFS 都会访问每个顶点、扫描每条边有限次，因此复杂度都是：

`O(V + E)`

若用邻接矩阵，则扫描某顶点邻接点要看整行，复杂度常写为 `O(V^2)`。

### 7. 连通性与生成树

DFS / BFS 不只是“遍历”，还可以：

- 判断图是否连通  
- 求连通分量个数  
- 构造 spanning tree  

例如对无向图，从某点做一次 DFS 后若仍有未访问顶点，则图不连通。

### 8. 最小生成树：Prim 与 Kruskal 的直觉

教材通常会介绍 MST（minimum spanning tree）概念：在带权连通无向图中，选 `n-1` 条边连接所有顶点，且总权值最小。

- **Prim**：从一个顶点开始，不断选连接“已选集合”与“未选集合”的最小边  
- **Kruskal**：按边权从小到大选边，只要不形成回路就加入  

这两者一个更像“扩点”，一个更像“选边”。

### 9. 最短路径：Dijkstra 的基础直觉

若边权非负，Dijkstra 通过不断确定“当前未确定顶点中距离源点最小者”来扩展最短路径集合，通常配合 priority queue 使用。它是 heap 在图算法中的经典应用。

### 10. 拓扑排序

在有向无环图（DAG）中，可以对顶点做线性排序，使每条有向边 `u -> v` 都满足 `u` 在 `v` 前。课程先修关系就是典型例子。

#### ASCII 图示：课程依赖

```text
Programming Basics -> Data Structures -> Algorithms
Programming Basics -> OOP
```

常见方法：

- 基于入度的 queue 方法  
- 基于 DFS 后序逆序的方法  

### 11. 图与树的区别

教材很喜欢考“树是图的特殊情形”。树满足：

- 连通  
- 无环  
- `n` 个结点恰有 `n-1` 条边  

图则更一般，可能不连通、可能有环、边数更自由。

### 各操作时间复杂度总览表

| 表示 / 操作 | 判断边 `(u,v)` | 遍历 `u` 的邻接点 | DFS/BFS 全图 | 空间复杂度 |
|---|---:|---:|---:|---:|
| 邻接矩阵 | `O(1)` | `O(V)` | `O(V^2)` | `O(V^2)` |
| 邻接表 | `O(deg(u))` | `O(deg(u))` | `O(V+E)` | `O(V+E)` |

---

## 模块二：应试考点

### 1. 期末常见考法

1. 根据图写出邻接矩阵或邻接表。  
2. 从指定顶点出发写出 DFS / BFS 访问序列。  
3. 判断连通分量个数。  
4. 比较邻接矩阵与邻接表优劣。  
5. 求最小生成树、最短路径或拓扑序。  

### 2. 复杂度推导套路

- 若图用邻接表表示，遍历每条边与顶点次数都有限，总复杂度 `O(V+E)`。  
- 若用邻接矩阵，扫描每个顶点邻接点要遍历整行矩阵，总体 `O(V^2)`。  
- 稀疏图优先想邻接表，稠密图邻接矩阵也有合理性。  

### 3. 手写代码评分关键步骤

- DFS/BFS 必须有 `visited`。  
- 无向图加边时，通常要双向加入。  
- 拓扑排序只适用于 DAG，若有环则不存在合法拓扑序。  
- Kruskal 常配合并查集，Prim 常配合最小堆。  

### 4. 易混淆概念对比

| 易混点 | 正确理解 |
|---|---|
| DFS vs BFS | DFS 深入回溯；BFS 分层扩展 |
| 树 vs 图 | 树是特殊图，图更一般 |
| 邻接矩阵 vs 邻接表 | 前者查边快，后者省空间 |
| 最短路径 vs 最小生成树 | 前者关注从源点到各点距离；后者关注连接全部顶点总边权最小 |

---

## 模块三：课程融合注记

- **与 SJTU 程序设计（C++）的关系**：图的实现综合使用数组、二维数组、链表 / 向量、队列、递归，是基础语法的集大成。  
- **与 CS106B 的关系**：graphs and backtracking 是 CS106B 后期主线。迷宫、word ladder、connected components、shortest path 等题，本质都可抽象为 graph search。  
- **与 CS106L 的关系**：现代 C++ 中通常会用 `vector<vector<int>>`、`unordered_map<int, vector<int>>`、`priority_queue` 等 STL 容器构图和跑算法，这些都建立在本章图论数据结构理解之上。  
- **与 SJTU 数据结构教材的关系**：图章节常把前面所有结构串起来——DFS 用递归/栈，BFS 用队列，Dijkstra/Prim 用 heap，Kruskal 用并查集。它是综合性最强的一章。  

STL 对应关系：

| 本章概念 | STL / 算法实现常用组件 |
|---|---|
| 邻接表 | `vector<vector<int>>` |
| BFS | `queue<int>` |
| DFS | 递归 / `stack<int>` |
| Dijkstra / Prim | `priority_queue` |

---

## 模块四：检测题目

### 1. 概念辨析题

为什么说树是图的一种特殊情形？

<details><summary>参考答案</summary>

因为树可以看作满足“连通且无环”的无向图，并且有 `n` 个顶点时恰有 `n-1` 条边。因此树是图的一个特殊类别。

</details>

### 2. 手写代码题

写一个基于邻接表的 DFS 函数框架，要求使用 `visited` 数组避免重复访问。

<details><summary>参考答案</summary>

```cpp
void dfs(int u, const vector<vector<int>>& adj, vector<bool>& visited) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs(v, adj, visited);
        }
    }
}
```

</details>

### 3. 复杂度分析题

图采用邻接表存储时，为什么 BFS 的时间复杂度是 `O(V+E)`？

<details><summary>参考答案</summary>

每个顶点至多入队出队一次，因此顶点相关代价为 `O(V)`；每条边在扫描邻接表时至多被检查常数次，因此边相关代价为 `O(E)`。合起来是 `O(V+E)`。

</details>

### 4. 输出预测题

若图的邻接表为：

```text
0: 1, 2
1: 0, 3
2: 0
3: 1
```

从 `0` 开始 BFS，访问序列是什么？（按邻接表给定顺序访问）

<details><summary>参考答案</summary>

访问顺序为：`0 1 2 3`。

</details>

### 5. 综合应用题

在什么情况下更适合使用邻接矩阵而不是邻接表？

<details><summary>参考答案</summary>

当图较稠密、顶点数不太大，且需要频繁判断任意两点之间是否有边时，更适合邻接矩阵，因为它查询边存在性的时间复杂度是 `O(1)`。

</details>

### 6. 易错陷阱题

判断：DFS 与 BFS 的时间复杂度一定不同，因为一个用栈/递归，一个用队列。

<details><summary>参考答案</summary>

错误。复杂度主要取决于访问顶点和扫描边的次数，而不是底层使用栈还是队列。对邻接表表示的图，DFS 与 BFS 都是 `O(V+E)`。

</details>

### 7. 拓扑排序题

为什么有环图不能进行合法拓扑排序？

<details><summary>参考答案</summary>

因为拓扑排序要求每条边 `u -> v` 中 `u` 必须排在 `v` 前。若存在环，则环上每个顶点都要求在另一个顶点之前，形成矛盾，因此不存在合法线性序。

</details>

### 8. 对比题

最短路径与最小生成树有什么本质区别？

<details><summary>参考答案</summary>

最短路径关注从某源点到某点或所有点的路径长度最小；最小生成树关注连接全部顶点且总边权最小。二者目标不同，得到的边集也不一定相同。

</details>