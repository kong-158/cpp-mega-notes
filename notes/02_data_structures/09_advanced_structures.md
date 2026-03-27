# 09 Advanced Structures：并查集、Trie、字符串结构与高级专题综述

> 对应教材主线：高级数据结构与扩展专题，结合课程后段常见结构，如并查集、字典树，以及对字符串/集合维护类结构的综合理解。  
> 本节目标：补全基础结构之外的重要高频专题，建立“按问题特征选结构”的整体视角。

---

## 模块一：正文讲解

当你学完线性表、树、堆、散列表、图之后，会发现有些问题仍然需要“更专门”的结构。例如：

- 动态维护若干连通集合，频繁询问两元素是否属于同一集合  
- 对大量字符串做前缀查询  
- 高效支持字符串模式匹配或集合压缩  

教材后段常把这些作为“高级结构”或“专题结构”介绍。它们不一定像数组、树那样普适，但在对应问题上往往极其高效。

### 1. 并查集（Disjoint Set Union, Union-Find）

并查集用于维护若干**不相交集合**。它支持两类核心操作：

- `find(x)`：查找元素 `x` 所属集合代表元  
- `unionSet(a, b)`：合并 `a` 与 `b` 所在集合  

它特别适合处理：

- 动态连通性  
- Kruskal 最小生成树  
- 分组归类问题  

#### ASCII 图示：集合合并

```text
初始：
{1} {2} {3} {4} {5}

union(1,2), union(3,4), union(2,3)

结果：
{1,2,3,4} {5}
```

### 2. 并查集的树形表示

并查集常用“父亲数组”表示，每个集合对应一棵树，根结点作为代表元。`find` 就是一路沿父指针找到根。

```cpp
#include <iostream>
#include <vector>
using namespace std;

class DSU {
private:
    vector<int> parent;
    vector<int> rankv;

public:
    DSU(int n) : parent(n), rankv(n, 0) {
        for (int i = 0; i < n; ++i) {
            parent[i] = i;            // 初始每个元素自成一个集合
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);   // 路径压缩
        }
        return parent[x];
    }

    void unionSet(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) {
            return;
        }

        if (rankv[ra] < rankv[rb]) {
            parent[ra] = rb;
        } else if (rankv[ra] > rankv[rb]) {
            parent[rb] = ra;
        } else {
            parent[rb] = ra;
            ++rankv[ra];
        }
    }
};
```

#### 代码解析

并查集的高效性来自两个优化：

1. **路径压缩**：`find` 时把访问路径上的结点直接连到根  
2. **按秩合并 / 按大小合并**：尽量让矮树挂到高树上  

这使得均摊复杂度几乎可视为常数，在理论上记作 `O(α(n))`，其中 `α` 是极慢增长的反 Ackermann 函数。

#### 易错点

1. 误把并查集当成普通树遍历结构。  
2. `union` 前忘记先各自 `find` 根。  
3. 把路径压缩写错，导致父指针失效。  

### 3. Trie（字典树 / 前缀树）

Trie 用于高效存储和检索字符串集合，尤其适合前缀查询。它不是靠整串比较，而是把字符串按字符逐层展开。

#### ASCII 图示：存储 `to, tea, ten`

```text
root
 └─ t
     ├─ o* 
     └─ e
         ├─ a*
         └─ n*

* 表示一个单词在此结束
```

```cpp
#include <iostream>
#include <string>
using namespace std;

struct TrieNode {
    TrieNode* child[26];
    bool isEnd;

    TrieNode() : isEnd(false) {
        for (int i = 0; i < 26; ++i) {
            child[i] = nullptr;
        }
    }
};

class Trie {
private:
    TrieNode* root;

public:
    Trie() {
        root = new TrieNode();
    }

    void insert(const string& word) {
        TrieNode* cur = root;
        for (char ch : word) {
            int idx = ch - 'a';
            if (cur->child[idx] == nullptr) {
                cur->child[idx] = new TrieNode();
            }
            cur = cur->child[idx];
        }
        cur->isEnd = true;
    }

    bool search(const string& word) const {
        TrieNode* cur = root;
        for (char ch : word) {
            int idx = ch - 'a';
            if (cur->child[idx] == nullptr) {
                return false;
            }
            cur = cur->child[idx];
        }
        return cur->isEnd;
    }

    bool startsWith(const string& prefix) const {
        TrieNode* cur = root;
        for (char ch : prefix) {
            int idx = ch - 'a';
            if (cur->child[idx] == nullptr) {
                return false;
            }
            cur = cur->child[idx];
        }
        return true;
    }
};
```

#### 代码解析

Trie 的时间复杂度通常与字符串长度 `L` 有关，而不是与集合大小 `n` 直接相关。因此对大量字符串的前缀查询非常高效。

### 4. Trie 与哈希表的区别

两者都能做字符串查找，但关注点不同：

- hash table 擅长判断某整串是否存在，平均 `O(L)`（计算 hash 也要看字符串长度）  
- Trie 特别擅长前缀查询、字典序遍历  

### 5. 字符串结构与模式匹配专题

教材有时会把字符串作为特殊线性表专门讲，也可能进一步介绍模式匹配（如 KMP）。如果从“数据结构”角度看，字符串的核心点不在字符本身，而在：

- 如何存储  
- 如何比较  
- 如何高效匹配与查询  

在更综合的视角里，Trie 是“按字符路径组织字符串集合”，KMP 则是“在单串匹配问题里利用前缀信息避免回退”。

### 6. 并查集在图中的应用

Kruskal 算法要按边权选边，但不能形成环。如何快速判断一条边两端是否已连通？并查集正好解决：

- 若 `find(u) == find(v)`，说明已连通，再加边会成环  
- 否则可加边并 `unionSet(u, v)`  

这体现了高级结构并不是孤立存在，而是常作为算法组件出现。

### 7. 高级结构的选择思想

学习高级结构的目标，并不是把一堆名字背下来，而是建立“看问题选结构”的直觉：

- 维护动态连通性：DSU  
- 快速前缀查询：Trie  
- 极值访问：Heap  
- 快速存在性判定：Hash Table  
- 有序查找：Balanced BST  

### 各操作时间复杂度总览表

| 结构 / 操作 | find/search | insert/union | delete | 特长 |
|---|---:|---:|---:|---|
| DSU | `O(α(n))` 均摊 | `O(α(n))` 均摊 | 一般不强调单元素删除 | 动态连通、集合合并 |
| Trie | `O(L)` | `O(L)` | `O(L)`（实现较复杂） | 前缀查询、字典序 |
| Hash Table | 平均 `O(1)` | 平均 `O(1)` | 平均 `O(1)` | 快速判存在 |
| Balanced BST | `O(log n)` | `O(log n)` | `O(log n)` | 有序维护 |

---

## 模块二：应试考点

### 1. 期末常见考法

1. 并查集 `find` / `union` 操作模拟。  
2. 说明路径压缩、按秩合并的作用。  
3. 给出若干单词，画出 Trie 结构。  
4. 比较 Trie、Hash、BST 在字符串查找中的优缺点。  
5. 在 Kruskal 中解释为何要用并查集。  

### 2. 复杂度推导套路

- DSU 常写均摊复杂度，带路径压缩和按秩合并时近似 `O(1)`，理论为 `O(α(n))`。  
- Trie 的操作复杂度按字符串长度 `L` 计算，而不是按结点总数直接计算。  
- 若题目问前缀查询谁更优，Trie 通常更自然。  

### 3. 手写代码评分关键步骤

- DSU 的 `find` 应返回根。  
- `union` 必须先对两个元素做 `find`。  
- Trie 插入时要逐字符建点。  
- 字符串结尾必须用 `isEnd` 标识，否则 `to` 与 `tea` 这种前缀关系会混淆。  

### 4. 易混淆概念对比

| 易混点 | 正确理解 |
|---|---|
| DSU 是不是用来遍历树 | 不是，它是集合维护结构 |
| Trie 查找是否与单词数线性相关 | 主要与字符串长度相关 |
| Hash 与 Trie 谁更快 | 看需求；判整串存在性常 hash，查前缀常 Trie |
| 并查集能方便删除集合元素吗 | 不擅长，这不是它的设计重点 |

---

## 模块三：课程融合注记

- **与 SJTU 程序设计（C++）的关系**：高级结构往往代码更长、更抽象，更考验类封装、数组/指针、递归与模块化能力。  
- **与 CS106B 的关系**：Trie 在字符串搜索题、自动补全题中高频出现；并查集在图连通性、Kruskal、岛屿合并问题中非常常见，是竞赛与算法题的重要工具。  
- **与 CS106L 的关系**：虽然 STL 没有直接提供标准 Trie/DSU 容器，但 `unordered_map`、`vector`、`string`、smart pointers 等现代 C++ 工具可以让这些结构实现得更安全、更工程化。  
- **与 SJTU 数据结构主线的关系**：本章让你意识到，数据结构并不只是教材前几章那些“基础结构”，而是一个按问题不断设计专用抽象的体系。  

STL / 工程实践对应：

| 本章结构 | 常见实现辅助 |
|---|---|
| DSU | `vector<int>` |
| Trie | 固定数组子节点 / `unordered_map<char, Node*>` |
| 字符串匹配结构 | `string`, `vector<int>` |

---

## 模块四：检测题目

### 1. 概念辨析题

并查集最擅长解决哪类问题？

<details><summary>参考答案</summary>

并查集最擅长维护若干不相交集合，并支持快速判断两个元素是否属于同一集合以及集合合并，典型应用是动态连通性与 Kruskal 最小生成树。

</details>

### 2. 手写代码题

写一个带路径压缩的 `find(int x)`。

<details><summary>参考答案</summary>

```cpp
int find(int x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]);
    }
    return parent[x];
}
```

</details>

### 3. 复杂度分析题

为什么 Trie 中插入一个长度为 `L` 的单词通常是 `O(L)`？

<details><summary>参考答案</summary>

因为插入时只需按字符从根向下走一遍，必要时创建新结点。每个字符处理一次，因此复杂度与单词长度成正比，为 `O(L)`。

</details>

### 4. 输出预测题

若向空 Trie 中依次插入 `to`、`tea`、`ten`，查询 `startsWith("te")` 和 `search("te")` 的结果分别是什么？

<details><summary>参考答案</summary>

`startsWith("te")` 为 `true`，因为存在此前缀；`search("te")` 为 `false`，因为 `te` 不是一个完整插入单词，只有前缀路径。

</details>

### 5. 综合应用题

为什么 Kruskal 算法通常配合并查集使用？

<details><summary>参考答案</summary>

因为 Kruskal 需要在选边时快速判断两端点是否已经属于同一连通分量，以避免形成回路。并查集能高效完成“判连通 + 合并集合”这两个操作。

</details>

### 6. 易错陷阱题

判断：Trie 之所以快，是因为它的查找复杂度总是 `O(1)`。

<details><summary>参考答案</summary>

错误。Trie 查找复杂度通常与字符串长度 `L` 成正比，为 `O(L)`；它的优势在于复杂度不直接依赖单词总数，并且前缀查询高效。

</details>

### 7. 对比题

在“只需要判断某单词是否出现过”与“需要查询所有以某前缀开头的单词”这两种需求下，Hash Table 与 Trie 分别更适合哪一种？

<details><summary>参考答案</summary>

只判断整词是否出现过时，Hash Table 通常更直接高效；需要高效前缀查询时，Trie 更适合，因为它天然按前缀组织字符串。

</details>

### 8. 结构选择题

若一个应用同时需要“快速判存在”和“按字典序输出全部字符串”，单用 hash table 是否理想？为什么？

<details><summary>参考答案</summary>

不理想。hash table 擅长快速判存在，但不维护字典序，按序输出不方便。若强调字典序，可考虑 Trie 或 balanced BST；若两种需求都强，可结合多种结构。

</details>