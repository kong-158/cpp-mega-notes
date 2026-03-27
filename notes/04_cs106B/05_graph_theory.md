# 05 Graph Theory：从网格搜索到一般图模型

> 参考覆盖基线：CS106B graphs、BFS、DFS、shortest path、topological ordering、state space search。  
> 本节定位：把递归、回溯、树结构统一提升为“状态 + 转移”的图论视角。

---

## 模块一：正文讲解

### 1. 为什么图是算法课程里最通用的模型

在 CS106B 里，图不是一个孤立章节，而是前面很多思想的汇总。递归让我们学会“从一个状态走向更小或更深状态”，回溯让我们学会“在分支间系统搜索”，树结构让我们理解“节点与连接关系”。图则进一步告诉我们：现实问题往往不是规则树，而是任意状态之间都可能有连接。网页跳转、课程依赖、社交关系、地图导航、字符串状态转换、棋盘移动，全都可以抽象为图。

暴力法面对这类问题时，常常是“把所有路径都试一遍”。这种做法在有环或分支很多时会迅速爆炸。CS106B 的图算法思维则强调两件事：第一，明确什么是节点、什么是边；第二，用系统化的访问策略避免重复、保证正确性，并尽可能利用图的结构信息。

### 2. 图的基本术语与建模方式

一个 graph 由 vertices（点）和 edges（边）组成。若边有方向，就是 directed graph；否则是 undirected graph。若边带权重，就是 weighted graph。

在算法问题中，最重要的不是死记术语，而是会建模：

- 地图中的城市是点，道路是边；
- 课程是点，先修关系是有向边；
- 单词 ladder 中每个单词是点，可一步变换的关系是边；
- 网格问题也能看作图，每个格子是点，相邻可移动关系是边。

这一步非常 Stanford：很多题表面不写 graph，内核却是 graph。

### 3. 邻接表：最常用的图表示

对于稀疏图，邻接表比邻接矩阵更自然，因为大多数图算法的核心操作就是“拿到当前点，访问所有邻居”。

```cpp
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

unordered_map<string, vector<string>> graph = {
    {"A", {"B", "C"}},
    {"B", {"D"}},
    {"C", {"D", "E"}},
    {"D", {"F"}},
    {"E", {}},
    {"F", {}}
};
```

#### 代码解析

- `unordered_map` 让节点名不必局限于整数；
- `vector<string>` 表示某节点所有出边终点；
- 若是无向图，往往需要双向加边。

#### 易错点

- 无向图只加单向边；
- 遍历时假设某节点一定在 map 中；
- 把“边数多寡”和“节点数多寡”混为一谈。

### 4. DFS：一条路走到底的深度优先搜索

Depth-First Search 的思想是：从当前节点出发，优先走向某个未访问邻居，并不断深入，直到无法继续时再回退。它特别适合递归表达。

```cpp
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

void dfs(const string& node,
         const unordered_map<string, vector<string>>& graph,
         unordered_set<string>& visited) {
    if (visited.count(node)) {
        return;
    }

    visited.insert(node);
    cout << node << " ";

    for (const string& neighbor : graph.at(node)) {
        dfs(neighbor, graph, visited);
    }
}
```

#### DFS 展开图示

```text
A
├── B
│   └── D
│       └── F
└── C
    ├── D
    └── E
```

如果从 `A` 开始并按邻接表顺序搜索，访问顺序可能是：`A B D F C E`。

#### 代码解析

- `visited` 是图搜索中的生命线；
- 一旦图有环，没有 `visited` 就可能无限递归；
- DFS 非常适合“判断连通性”“枚举连通块”“检测是否可达”等任务。

#### 与暴力法对比

暴力想法是“走所有路径再看有没有到终点”，DFS 则是“系统地把所有点至多访问一次”，复杂度从路径级爆炸，收缩为图规模级别。

### 5. BFS：按层推进，因此天然适合无权最短路

Breadth-First Search 的关键思想是按距离层次扩张。先访问距离起点 1 步的所有点，再访问 2 步的所有点，以此类推。因此在无权图中，第一次到达某节点时，所走步数一定最少。

```cpp
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

void bfs(const string& start,
         const unordered_map<string, vector<string>>& graph) {
    queue<string> q;
    unordered_set<string> visited;

    q.push(start);
    visited.insert(start);

    while (!q.empty()) {
        string cur = q.front();
        q.pop();
        cout << cur << " ";

        for (const string& neighbor : graph.at(cur)) {
            if (!visited.count(neighbor)) {
                visited.insert(neighbor);
                q.push(neighbor);
            }
        }
    }
}
```

#### 层次图示

```text
Level 0: A
Level 1: B, C
Level 2: D, E
Level 3: F
```

#### 代码解析

- `queue` 保证先进先出，即先扩张更近的一层；
- `visited` 通常在入队时标记，而不是出队时标记，避免重复入队；
- BFS 不一定比 DFS “更高级”，它只是适合不同目标。

#### 易错点

- 把 `visited.insert` 放到出队时，导致节点重复入队；
- 把 BFS 用在带权最短路上；
- 认为 BFS 找到的是“任意路径”，实际上是“最少边数路径”。

### 6. 路径恢复：不仅要知道能到，还要知道怎么到

很多题不满足于输出 `true/false`，而是要求恢复实际路径。标准做法是：在搜索过程中记录每个节点第一次被访问时的前驱节点。

```cpp
#include <algorithm>

vector<string> shortestPath(const string& start,
                            const string& goal,
                            const unordered_map<string, vector<string>>& graph) {
    queue<string> q;
    unordered_set<string> visited;
    unordered_map<string, string> parent;

    q.push(start);
    visited.insert(start);
    parent[start] = "";

    while (!q.empty()) {
        string cur = q.front();
        q.pop();

        if (cur == goal) {
            break;
        }

        for (const string& neighbor : graph.at(cur)) {
            if (!visited.count(neighbor)) {
                visited.insert(neighbor);
                parent[neighbor] = cur;
                q.push(neighbor);
            }
        }
    }

    if (!visited.count(goal)) {
        return {};
    }

    vector<string> path;
    for (string cur = goal; cur != ""; cur = parent[cur]) {
        path.push_back(cur);
    }
    reverse(path.begin(), path.end());
    return path;
}
```

#### 状态回溯图示

```text
goal <- D <- B <- A

reverse 后：A -> B -> D -> goal
```

### 7. 连通块问题：图搜索最常见应用之一

如果题目问“有多少个岛屿”“社交网络里有几个互不连通的群体”“矩阵里有多少块连通区域”，本质都是 connected components 问题。做法通常是：遍历所有节点，遇到一个未访问节点就启动一次 DFS/BFS，这次搜索会吃掉整个连通块。

```cpp
int countComponents(const unordered_map<string, vector<string>>& graph) {
    unordered_set<string> visited;
    int components = 0;

    for (const auto& [node, _] : graph) {
        if (!visited.count(node)) {
            ++components;
            dfs(node, graph, visited);
        }
    }
    return components;
}
```

#### 易错点

- 只从单一起点开始搜索，却忘了图可能不连通；
- 混淆“图中节点数”和“连通块数”；
- 在无向图中忘了双向建边，导致块数判断错误。

### 8. Topological Sort：依赖关系中的线性化

有些图问题不是问“能否到达”，而是问“谁必须先做”。比如课程先修、编译依赖、任务调度。这类问题若能抽象为有向无环图 DAG，就可以做拓扑排序。

Kahn 算法思路是：

1. 统计每个节点入度；
2. 把所有入度为 0 的点入队；
3. 每次弹出一个点放入答案，并删去它的出边；
4. 新出现的入度为 0 的点继续入队。

```cpp
#include <queue>

vector<string> topoSort(const unordered_map<string, vector<string>>& graph) {
    unordered_map<string, int> indegree;

    for (const auto& [u, neighbors] : graph) {
        if (!indegree.count(u)) indegree[u] = 0;
        for (const string& v : neighbors) {
            ++indegree[v];
        }
    }

    queue<string> q;
    for (const auto& [node, deg] : indegree) {
        if (deg == 0) q.push(node);
    }

    vector<string> order;
    while (!q.empty()) {
        string cur = q.front();
        q.pop();
        order.push_back(cur);

        if (!graph.count(cur)) continue;
        for (const string& nxt : graph.at(cur)) {
            --indegree[nxt];
            if (indegree[nxt] == 0) {
                q.push(nxt);
            }
        }
    }

    return order;
}
```

#### 依赖图示

```text
CS101 -> CS102 -> CS201
   \                 ^
    -> Math101 ------|
```

### 9. 图算法中的复杂度意识

DFS 与 BFS 在邻接表表示下，时间复杂度通常都是 `O(V + E)`，其中 `V` 是点数，`E` 是边数。这个结论很重要，因为它体现了图算法不是按“所有路径数”计价，而是按“每个点、每条边至多被系统处理有限次”计价。

这正是从暴力枚举到结构化搜索的本质跃迁。

---

## 模块二：深度拓展

### 1. Stanford 专属：state space search

Stanford 很强调把很多“看似不是图”的题，重新视为 state space search。也就是说，节点不一定是真实地图上的点，也可能是一个字符串状态、棋盘布局、单词、页面、程序配置。只要状态之间存在合法转移，就能用 graph search。

### 2. 经典面试题映射

本节可直接映射到 `Number of Islands`、`Clone Graph`、`Course Schedule`、`Word Ladder`、`Rotting Oranges`、`Open the Lock`、`Shortest Path in Binary Matrix` 等经典题。

### 3. 工程中的体现

搜索引擎爬虫、社交关系推荐、依赖构建系统、地图导航、服务调用链分析、网络拓扑发现，本质都离不开 graph traversal 与 shortest path 思维。

---

## 模块三：课程融合注记

### 1. 与 SJTU 数据结构的关系

SJTU 数据结构已经介绍图的表示、遍历和基本性质；CS106B 在此基础上更强调“把问题抽象成图”的能力。也就是说，前者更偏知识体系，后者更偏建模与应用。

### 2. 用 CS106L 现代 C++ 改写

现代 C++ 中，图常可用 `unordered_map<T, vector<T>>`、`queue`、`stack`、`unordered_set` 直接表达；若节点类型更复杂，可用 `struct`、`tuple`、structured bindings；若想写更泛型的搜索框架，可结合 template 与 lambda。

### 3. 与 SJTU 程设基础语法结合

图题很容易暴露基础语法问题：容器是否初始化正确、遍历写法是否安全、引用和值传递是否合适、坐标边界是否完整。算法思想不能代替基本编码准确性。

---

## 模块四：检测题目

### 1. 概念辨析题

为什么说 BFS 在无权图中能保证最短路径，而 DFS 一般不能？

<details><summary>参考答案</summary>

因为 BFS 按层扩张，先访问所有距离起点 1 条边的节点，再访问距离 2 条边的节点，因此第一次到达某节点时所用边数最少。DFS 则可能先沿一条很深但不短的路径走下去，因此不能保证首次找到的路径最短。

</details>

### 2. 手写代码题

写出一个函数框架 `bool hasPath(start, goal)`，用 DFS 判断图中两点是否连通。

<details><summary>参考答案</summary>

```cpp
bool hasPathDFS(const string& cur,
                const string& goal,
                const unordered_map<string, vector<string>>& graph,
                unordered_set<string>& visited) {
    if (cur == goal) return true;
    if (visited.count(cur)) return false;

    visited.insert(cur);
    for (const string& nxt : graph.at(cur)) {
        if (hasPathDFS(nxt, goal, graph, visited)) {
            return true;
        }
    }
    return false;
}
```

</details>

### 3. 复杂度分析题

请推导为什么邻接表上的 BFS/DFS 时间复杂度是 `O(V + E)`。

<details><summary>参考答案</summary>

每个节点最多入队 / 出队或进入递归一次，因此与节点相关的总代价是 `O(V)`；每条边在遍历某节点的邻接表时最多被检查常数次，因此与边相关的总代价是 `O(E)`。故总时间复杂度为 `O(V + E)`。

</details>

### 4. 输出预测题

若图为 `A -> {B, C}`，`B -> {D}`，`C -> {}`，`D -> {}`，且 DFS 总按邻接表顺序访问，`dfs(A)` 的一个可能输出是什么？

<details><summary>参考答案</summary>

输出为 `A B D C`。

</details>

### 5. 综合应用题

“岛屿数量”这类二维网格题为什么本质上是图的连通块问题？

<details><summary>参考答案</summary>

因为每个陆地格子可以视作一个节点，相邻陆地之间存在边。题目要求统计多少个互不连通的陆地区域，本质就是统计图中连通块数量。

</details>

### 6. 易错陷阱题

判断正误：只要图里有环，DFS 就不能使用。

<details><summary>参考答案</summary>

错误。图里有环时 DFS 仍然完全可以使用，只是必须配合 `visited` 集合避免无限重复访问。

</details>

### 7. 易错陷阱题

为什么在 BFS 中通常在“入队时”标记 `visited`，而不是“出队时”标记？

<details><summary>参考答案</summary>

因为若等到出队时才标记，多个前驱节点可能把同一节点重复入队，导致队列中出现大量重复状态。入队时立即标记，可以保证每个节点至多入队一次。

</details>
