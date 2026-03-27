# 07 Hash Tables：散列表、哈希函数与冲突处理

> 对应教材主线：查找表、散列思想、hash function、冲突、拉链法、开放寻址法及性能分析。  
> 本节目标：理解“以空间换时间”的查找思想，掌握常见冲突处理方法与装填因子对性能的影响。

---

## 模块一：正文讲解

顺序查找是 `O(n)`，BST 平均可到 `O(log n)`，那么还能不能更快？教材在查找章节中给出的答案是：若允许通过关键字直接计算存储位置，就有机会把平均查找时间降到接近 `O(1)`。这就是 **hash table** 的核心思想。

### 1. 散列思想：由关键字直接定位

若有一个函数 `H(key)`，能把关键字映射到表地址，那么查找时不必比较很多次，而是直接到该地址查看。理想情况下，一次命中即可。

例如简单地用：

`H(key) = key % m`

若 `m` 选得合适，关键字分布较均匀，查找速度就非常快。

#### ASCII 图示：散列映射

```text
key: 18  41  22  44  59

H(key) = key % 10

18 -> 8
41 -> 1
22 -> 2
44 -> 4
59 -> 9
```

### 2. 哈希函数的要求

好的 hash function 应尽量满足：

1. 计算简单  
2. 地址分布均匀  
3. 尽量减少冲突  

教材会介绍直接定址法、除留余数法、数字分析法、平方取中法等。考试里最常见还是除留余数法：

`H(key) = key mod p`

其中 `p` 常取不大于表长的质数。

### 3. 冲突不可避免

由于关键字集合往往远大于表地址范围，不同 key 可能映射到同一地址，这称为 **collision**。例如：

```text
H(18) = 8
H(28) = 8
H(38) = 8
```

因此散列表设计的重点不仅是哈希函数，还包括**冲突处理**。

### 4. 拉链法（separate chaining）

拉链法的做法是：每个表项不只存一个元素，而是存一个链表头，所有映射到同一地址的元素都挂到这条链上。

#### ASCII 图示：拉链法

```text
index
0 -> NULL
1 -> 41 -> 51 -> NULL
2 -> 22 -> NULL
3 -> NULL
4 -> 44 -> NULL
5 -> NULL
8 -> 18 -> 28 -> 38 -> NULL
9 -> 59 -> NULL
```

```cpp
#include <iostream>
using namespace std;

struct HashNode {
    int key;
    HashNode* next;
    HashNode(int value, HashNode* nxt = nullptr) : key(value), next(nxt) {}
};

class HashTableChaining {
private:
    static const int M = 10;
    HashNode* table[M];

    int hash(int key) const {
        return key % M;
    }

public:
    HashTableChaining() {
        for (int i = 0; i < M; ++i) {
            table[i] = nullptr;
        }
    }

    void insert(int key) {
        int idx = hash(key);
        table[idx] = new HashNode(key, table[idx]);
    }

    bool search(int key) const {
        int idx = hash(key);
        HashNode* cur = table[idx];
        while (cur != nullptr) {
            if (cur->key == key) {
                return true;
            }
            cur = cur->next;
        }
        return false;
    }
};
```

#### 代码解析

拉链法中，插入通常比较简单，直接头插到对应桶链表。查找时先算桶号，再在该链中线性扫描。若分布均匀，链不会太长，平均效率仍很高。

#### 易错点

1. 认为发生冲突就说明哈希函数错误。其实冲突是正常现象。  
2. 拉链法查找时忘记只扫描对应桶，而不是全表扫描。  

### 5. 开放寻址法（open addressing）

开放寻址法不使用链表，而是在发生冲突时继续探测其他空位置。常见方法：

- 线性探测：`(H(key) + i) mod m`  
- 二次探测：`(H(key) + i^2) mod m`  
- 双重散列  

#### 线性探测示意

```text
表长 m = 10
插入 18 -> 8
插入 28 -> 8 冲突 -> 9
插入 38 -> 8 冲突 -> 9 冲突 -> 0
```

```cpp
#include <iostream>
using namespace std;

class HashTableOpenAddressing {
private:
    static const int M = 11;
    int table[M];
    bool used[M];

    int hash(int key) const {
        return key % M;
    }

public:
    HashTableOpenAddressing() {
        for (int i = 0; i < M; ++i) {
            used[i] = false;
        }
    }

    bool insert(int key) {
        int idx = hash(key);
        int start = idx;

        while (used[idx]) {
            idx = (idx + 1) % M;      // 线性探测
            if (idx == start) {
                return false;          // 表满
            }
        }

        table[idx] = key;
        used[idx] = true;
        return true;
    }

    bool search(int key) const {
        int idx = hash(key);
        int start = idx;

        while (used[idx]) {
            if (table[idx] == key) {
                return true;
            }
            idx = (idx + 1) % M;
            if (idx == start) {
                break;
            }
        }
        return false;
    }
};
```

#### 代码解析

开放寻址法中，所有元素都在主表内，没有链表额外开销。但删除会更麻烦，因为简单清空可能破坏后续探测链，因此常需要“删除标记”。

### 6. 装填因子（load factor）

装填因子是散列表性能分析的核心参数：

`α = 元素个数 / 表长`

它表示表有多“满”。

- 对拉链法，`α` 可超过 1  
- 对开放寻址法，`α` 必须小于 1  

随着 `α` 增大，冲突概率上升，平均查找长度也会变长。因此真实系统里常通过 **rehashing / resize** 控制装填因子。

### 7. 平均查找长度 ASL

教材很重视 ASL（Average Search Length）。它表示平均一次查找所需比较次数。散列表优秀之处在于，在哈希函数合适、装填因子适中时，ASL 可以接近常数。

但要牢记：

- 平均查找：常接近 `O(1)`  
- 最坏情况：仍可能退化到 `O(n)`  

### 8. 散列表与其他查找结构比较

散列表并不“万能”。它擅长快速判存在、插入、删除，但不擅长：

- 维护有序性  
- 区间查询  
- 输出有序遍历结果  

这也是为什么 `unordered_map` 很快，但若你需要有序迭代，往往仍选 `map`。

### 各操作时间复杂度总览表

| 结构 / 操作 | search | insert | delete | ordered traversal |
|---|---:|---:|---:|---:|
| Hash Table（平均） | `O(1)` | `O(1)` | `O(1)` | 不擅长 |
| Hash Table（最坏） | `O(n)` | `O(n)` | `O(n)` | 不擅长 |
| BST / Balanced BST | `O(log n)` | `O(log n)` | `O(log n)` | `O(n)` 可有序 |

---

## 模块二：应试考点

### 1. 期末常见考法

1. 根据给定哈希函数，模拟插入过程。  
2. 区分拉链法与开放寻址法。  
3. 计算装填因子与 ASL。  
4. 比较散列表与二叉查找树的适用场景。  
5. 说明开放寻址删除为什么不能简单清空。  

### 2. 复杂度推导套路

- 哈希表通常强调平均复杂度，而非最坏复杂度。  
- 分析时要把“哈希函数分布均匀、装填因子较低”作为平均性能好的前提。  
- 若题目问最坏情况，必须敢写 `O(n)`，不能机械写 `O(1)`。  

### 3. 手写代码评分关键步骤

- 哈希地址计算要正确。  
- 冲突后探测序列不能写错。  
- 拉链法插入需正确挂链。  
- 开放寻址查找要按与插入一致的探测顺序继续找。  

### 4. 易混淆概念对比

| 易混点 | 正确理解 |
|---|---|
| 哈希函数好就不会冲突 | 错，冲突只可减少，不可完全避免 |
| hash table 查找永远 `O(1)` | 平均接近 `O(1)`，最坏可能 `O(n)` |
| 拉链法 vs 开放寻址法 | 前者链外存，后者表内探测 |
| 装填因子越大越好 | 错，过大意味着冲突严重 |

---

## 模块三：课程融合注记

- **与 SJTU 程序设计（C++）的关系**：散列表实现需要数组、链表、模运算、类封装等基础能力。  
- **与 CS106B 的关系**：大量算法题用 hash 来做去重、计数、two-sum、前缀和优化。很多看似“算法技巧”的题，本质都是用散列表把查找从 `O(n)` 降到平均 `O(1)`。  
- **与 CS106L 的关系**：`std::unordered_set` 与 `std::unordered_map` 正是哈希表思想的 STL 实现；而 `set` / `map` 则对应 balanced BST。两者选择，本质上就是“是否需要有序性”与“平均常数时间”之间的权衡。  
- **与 SJTU 程序设计基础语法的支撑关系**：链地址法依赖链表实现，开放寻址依赖数组与状态标记，都是基础语法与指针能力的直接应用。  

STL 对应关系：

| 本章结构 | STL 对应 |
|---|---|
| Hash Table | `std::unordered_set`, `std::unordered_map` |
| Chaining / Open addressing | STL 底层实现思想参考 |
| Ordered map 对照 | `std::map`, `std::set` |

---

## 模块四：检测题目

### 1. 概念辨析题

哈希表为什么常被称为“以空间换时间”？

<details><summary>参考答案</summary>

因为它通过预留一张较大的地址表，让关键字可直接或近似直接定位，从而减少比较次数、提高查找速度；代价是需要额外表空间，并且可能存在空槽浪费。

</details>

### 2. 手写代码题

写出一个简单哈希函数 `int hash(int key)`，表长为 `11`，使用除留余数法。

<details><summary>参考答案</summary>

```cpp
int hash(int key) {
    return key % 11;
}
```

</details>

### 3. 复杂度分析题

说明哈希表查找为何常说是平均 `O(1)` 而不是绝对 `O(1)`。

<details><summary>参考答案</summary>

因为平均情况下，在哈希函数分布均匀、装填因子合理时，只需访问常数个位置即可找到元素；但若冲突严重，可能需要探测或遍历很长链，最坏仍会达到 `O(n)`。

</details>

### 4. 输出预测题

设表长 `10`，哈希函数 `H(key)=key%10`，线性探测插入 `18, 28, 38` 后，它们分别落在哪些位置？

<details><summary>参考答案</summary>

`18` 落在 8；`28` 原应在 8，冲突后落在 9；`38` 原应在 8，8 和 9 已占用，因此落在 0。

</details>

### 5. 综合应用题

在什么场景下更适合选 `unordered_map` 而不是 `map`？

<details><summary>参考答案</summary>

当主要需求是快速插入、删除、查找，且不要求键有序、不需要区间查询时，更适合 `unordered_map`，因为其平均复杂度通常接近 `O(1)`。

</details>

### 6. 易错陷阱题

判断：若使用拉链法，则装填因子绝不能超过 1。

<details><summary>参考答案</summary>

错误。拉链法允许多个元素挂在同一桶上，因此装填因子可以超过 1；只是装填因子过大时链会变长，平均查找性能下降。

</details>

### 7. 比较题

拉链法与开放寻址法相比，各自一个显著优点是什么？

<details><summary>参考答案</summary>

拉链法的优点是删除较方便，且表满压力较小；开放寻址法的优点是元素都在数组中，局部性较好，不需要链表指针额外空间。

</details>

### 8. 应用题

若需要维护一组学生学号，并频繁判断“某学号是否已经出现过”，散列表为什么通常比顺序表更合适？

<details><summary>参考答案</summary>

因为顺序表查找通常要线性扫描，复杂度为 `O(n)`；散列表在平均情况下可通过哈希地址快速定位，查找接近 `O(1)`，更适合高频存在性判定。

</details>