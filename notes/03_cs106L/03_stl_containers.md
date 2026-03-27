# 03 STL Containers：sequence containers、adaptors、associative containers

> 参考覆盖：CS106L `WL5_Containers`，并结合课程中对 `vector / deque / list / stack / queue / set / map / unordered_*` 的介绍扩展。  
> 本节重点：不仅会“背接口”，更要理解**容器选择 = 数据组织方式 + 操作复杂度 + 迭代器稳定性 + 内存模型**。

---

## 模块一：正文讲解

### 1. STL 容器体系总览

CS106L 在这一讲里把 STL 主要分为三大类：

1. **Sequence containers**：按位置组织元素，如 `vector`、`deque`、`list`；
2. **Container adaptors**：在底层容器之上限制接口，如 `stack`、`queue`、`priority_queue`；
3. **Associative containers**：按键或有序关系组织元素，如 `set`、`map`，以及哈希版 `unordered_set`、`unordered_map`。

和 SJTU 数据结构最大的差别在于：SJTU 往往要求你手写“结构的实现”；CS106L 更关注“该用哪种现成抽象，以及为什么”。

---

### 2. `std::vector`：默认首选容器

`std::vector` 是动态数组，是绝大多数场景的首选。CS106L 明确给出建议：**vector: use for most purposes**。

定义上，`vector` 是一段连续内存上的可变长数组，支持随机访问，尾部插入高效。

```cpp
#include <iostream>
#include <vector>

int main() {
    std::vector<int> vec{1, 2, 3};

    // 尾部追加元素，均摊 O(1)
    vec.push_back(4);

    // 随机访问 O(1)
    vec[1] = 20;

    for (size_t i = 0; i < vec.size(); ++i) {
        std::cout << vec[i] << ' ';
    }
    std::cout << std::endl;
    return 0;
}
```

底层原理：

- vector 内部通常维护一块连续数组；
- 有 `size` 和 `capacity` 两个概念；
- 当尾插导致容量不足时，会重新分配更大的内存并搬迁元素；
- 因此随机访问快，但头部插入/中间插入可能很贵。

CS106L 讲义特别强调：`operator[]` **不做边界检查**，这符合 C++ “不为你没要求的安全支付额外成本”的哲学。

```cpp
std::vector<int> vec{5, 6};
vec[2] = 4; // undefined behavior
```

易错点：

- 把 `[]` 当成一定安全；
- 误以为 `push_back` 永远是严格 O(1)，忽略扩容时搬迁；
- 在频繁头插场景硬用 vector。

---

### 3. `reserve`、`size`、`capacity`

CS106L 在 supplemental material 中强调了 vector 的性能最佳实践：**如果已知大致元素个数，优先 `reserve`。**

```cpp
#include <vector>

int main() {
    std::vector<int> vec;
    vec.reserve(1000000); // 预留容量，避免多次扩容

    for (int i = 0; i < 1000000; ++i) {
        vec.push_back(i);
    }
}
```

代码解析：

- `size()` 是当前元素个数；
- `capacity()` 是当前已分配的可容纳元素数；
- `reserve(n)` 不改变元素个数，只改变容量计划。

易错点：

- 误把 `reserve` 当成 `resize`；
- `reserve(100)` 后直接使用 `vec[99]`，这是错误的，因为 `size()` 仍可能为 0。

---

### 4. `std::deque`：双端高效插删

CS106L 把 `deque` 作为“你真的需要高效头插头删时”的选择。它的接口与 `vector` 非常接近，但额外支持 `push_front` / `pop_front`。

```cpp
#include <deque>
#include <iostream>

int main() {
    std::deque<int> deq{5, 6};
    deq.push_front(3);  // {3, 5, 6}
    deq.push_back(7);   // {3, 5, 6, 7}
    deq.pop_back();     // {3, 5, 6}

    std::cout << deq[1] << std::endl; // 5
    return 0;
}
```

底层原理：

- `deque` 通常不是单块连续数组；
- 常见实现是分块数组 + 索引结构；
- 因而支持双端操作较高效；
- 但随机访问性能通常略逊于 vector，且内存局部性不如连续数组。

易错点：

- 误以为 deque 任意位置插入都和 list 一样快；
- 误以为 deque 内存也是严格连续的，因此直接拿其底层指针做假设。

---

### 5. `std::list`：链表容器

`std::list` 在现代工程里远没有 vector 常见，CS106L 甚至说“very rarely”。它适用于已知插入点、频繁在中间插删、需要 splice/join 等操作的场景。

```cpp
#include <iostream>
#include <list>

int main() {
    std::list<int> lst{5, 6};
    lst.push_front(3); // {3, 5, 6}
    lst.push_back(7);  // {3, 5, 6, 7}

    for (int x : lst) {
        std::cout << x << ' ';
    }
    std::cout << std::endl;
}
```

底层原理：

- 通常为双向链表；
- 节点分散在堆上，不支持随机访问；
- 已知迭代器位置时插入删除快；
- 但缓存局部性差，额外指针开销大。

易错点：

- 想用 `lst[i]`，这是不支持的；
- 在只需要尾插 + 遍历的场景使用 list，往往反而更慢。

---

### 6. container adaptors：`stack`、`queue`

CS106L 用 bank vault / wrapper 的比喻解释 adaptor：它不是新数据结构底层实现，而是**限制访问方式的包装器**。

#### `std::stack`

```cpp
#include <iostream>
#include <stack>

int main() {
    std::stack<int> st;
    st.push(10);
    st.push(20);

    std::cout << st.top() << std::endl; // 20
    st.pop();
    std::cout << st.top() << std::endl; // 10
}
```

#### `std::queue`

```cpp
#include <iostream>
#include <queue>

int main() {
    std::queue<int> q;
    q.push(1);
    q.push(2);

    std::cout << q.front() << std::endl; // 1
    q.pop();
    std::cout << q.front() << std::endl; // 2
}
```

底层原理：

- `stack` / `queue` 默认通常基于 `deque`；
- 它们故意不暴露随机访问接口，防止误用；
- 这是一种“通过接口约束表达抽象语义”的设计。

易错点：

- 误以为 stack/queue 自己就是“底层结构”；
- 想遍历 stack/queue 元素，标准接口并不鼓励这样做。

---

### 7. `std::set` 与 `std::map`

这两类有序关联容器是 CS106L 与 Stanford Library 做对照的重点。

#### `set`

```cpp
#include <iostream>
#include <set>

int main() {
    std::set<int> s;
    s.insert(3);
    s.insert(1);
    s.insert(3); // 重复元素不会再插入

    for (int x : s) {
        std::cout << x << ' '; // 1 3
    }
    std::cout << std::endl;
}
```

#### `map`

```cpp
#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<int, std::string> mp;
    mp[1] = "one";
    mp[2] = "two";

    for (const auto& [key, value] : mp) {
        std::cout << key << ":" << value << std::endl;
    }
}
```

底层原理：

- 有序 `set/map` 通常基于平衡二叉搜索树（如红黑树）；
- 元素按照 `operator<` 定义的顺序存储；
- 查找、插入、删除通常是 O(log n)。

CS106L 还特别强调：`std::map<K, V>` 的元素类型其实是 `std::pair<const K, V>`。键是 `const`，因为若能随意修改键，会破坏树的有序结构。

易错点：

- 使用 `mp[key]` 只想查询，但它会在 key 不存在时自动插入默认值；
- 误以为 set/map 不需要可比较性。其实默认必须支持 `<`。

---

### 8. `unordered_set` 与 `unordered_map`

它们是哈希版关联容器，对应 SJTU 数据结构中的哈希表思想。

```cpp
#include <iostream>
#include <string>
#include <unordered_map>

int main() {
    std::unordered_map<std::string, int> freq;
    freq["apple"]++;
    freq["banana"] += 2;

    std::cout << freq["apple"] << std::endl;  // 1
    std::cout << freq["banana"] << std::endl; // 2
}
```

底层原理：

- 基于 hash function，把 key 映射到 bucket；
- 平均查找/插入/删除是 O(1)；
- 最坏情况退化到 O(n)。

易错点：

- 误以为哈希容器迭代顺序稳定；
- 自定义类型做 key 却没提供 hash；
- 在需要有序输出时错误使用 unordered_map。

---

## 模块二：深度拓展

### 1. 工程中的容器选型思路

#### `vector`

适用于：

- 绝大多数顺序存储；
- 高频随机访问；
- 算法库配合；
- 内存局部性敏感的数值计算。

#### `deque`

适用于：

- 滑动窗口；
- 双端 BFS；
- 需要频繁从头尾两端插删。

#### `list`

适用于：

- 你已经拿到某个位置的迭代器，并频繁在该位置附近插删；
- 需要稳定迭代器、splice 等特殊操作。

#### `map/set`

适用于：

- 需要自动维持有序；
- 需要范围查询、lower_bound/upper_bound；
- 迭代结果顺序有语义。

#### `unordered_map/unordered_set`

适用于：

- 主要需求是存在性判断、频次统计、快速索引；
- 不关心顺序；
- 平均性能优先。

---

### 2. C++ 标准演进

- **C++11**：`unordered_map/set`、initializer list、move semantics 让容器生态更现代；
- **C++14**：容器接口本身变化不大，但语言支持更平滑；
- **C++17**：`emplace` 家族更成熟，structured binding 让 map 遍历更优雅；
- **C++20**：`contains()` 被加入有序和无序关联容器，接口更贴近 Stanford 风格与自然语言。

例如：

```cpp
if (s.contains(x)) { ... } // C++20
```

比过去的 `s.count(x)` 语义更直接。

---

### 3. 与 Python / Java 的对比理解

#### 对比 Python

- `list` 更像动态数组，对应 C++ `vector` 而不是 `list`；
- `dict` 对应 `unordered_map` 更贴切；
- `set` 对应哈希集合，默认无序。

所以初学者最容易误解的一点是：**Python list ≠ C++ list**。

#### 对比 Java

- Java `ArrayList`≈`vector`；
- `LinkedList`≈`list/deque` 的部分用途，但 Java 中更常被当双端队列用；
- `HashMap`≈`unordered_map`；
- `TreeMap`≈`map`。

---

## 模块三：课程融合注记

### 1. STL 如何对应 SJTU 数据结构的手写实现

- `vector` 对应顺序表 / 动态数组；
- `list` 对应双向链表；
- `stack` / `queue` 对应栈与队列 ADT；
- `map/set` 对应平衡搜索树集合；
- `unordered_map/unordered_set` 对应哈希表。

SJTU 数据结构教你“这些东西如何实现”；CS106L 教你“什么时候该直接用标准实现”。两者并不冲突，反而是前者提供底层直觉，后者提供工程判断。

### 2. 现代特性如何让 CS106B 算法写法更简洁

CS106B 中大量 BFS/DFS/频次统计问题，若采用 CS106L 风格：

- `unordered_map<string, int>` 做词频；
- `queue<State>` 做 BFS；
- `priority_queue<Node>` 做 Dijkstra / A*；
- `vector<vector<int>>` 做图邻接表。

算法会更接近“直接表达思路”，而不是把精力耗在手写底层结构上。

### 3. 模板 / 泛型如何扩展 SJTU OOP 思维

容器本身就是模板类。你在 SJTU OOP 中学到“类封装状态与行为”，而在 CS106L 中进一步看到：**一个类不必只服务一种类型，它可以把元素类型参数化。** 这正是 STL 容器的核心设计哲学。

---

## 模块四：检测题目

### 1. 概念辨析题

为什么 CS106L 推荐“默认先考虑 `std::vector`”？

<details><summary>参考答案</summary>

因为 `vector` 在大多数常见场景下同时兼顾了随机访问效率、尾插性能、内存局部性和与算法库的兼容性。很多问题真正需要的就是“可变长数组”，而不是链表或双端队列。

</details>

### 2. 手写代码题

写代码：使用 `std::map<std::string, int>` 统计一个字符串数组中每个单词出现次数。

<details><summary>参考答案</summary>

```cpp
#include <map>
#include <string>
#include <vector>

std::map<std::string, int> countWords(const std::vector<std::string>& words) {
    std::map<std::string, int> freq;
    for (const auto& w : words) {
        freq[w]++;
    }
    return freq;
}
```

</details>

### 3. 复杂度分析题

对 `std::map<int, int>` 连续插入 `n` 个互异键，时间复杂度是多少？如果换成 `std::unordered_map<int, int>`，平均复杂度与最坏复杂度分别是什么？

<details><summary>参考答案</summary>

`map` 每次插入通常 O(log n)，连续插入 `n` 次总复杂度 O(n log n)。  
`unordered_map` 平均每次插入 O(1)，总平均 O(n)；最坏情况下每次可退化为 O(n)，总最坏 O(n^2)。

</details>

### 4. 输出预测题

下面程序输出什么？

```cpp
#include <iostream>
#include <set>
using namespace std;

int main() {
    set<int> s{3, 1, 4, 1, 5};
    for (int x : s) cout << x << ' ';
}
```

<details><summary>参考答案</summary>

输出：

```cpp
1 3 4 5
```

因为 `set` 自动去重并按升序存储。

</details>

### 5. 综合应用题

什么时候应当选择 `map` 而不是 `unordered_map`？

<details><summary>参考答案</summary>

当你需要有序遍历、范围查询（如 `lower_bound`）、按键排序输出，或者不想为自定义类型写 hash 时，应优先使用 `map`。如果只追求平均快速查找、且不关心顺序，通常 `unordered_map` 更合适。

</details>

### 6. 易错陷阱题

解释为什么下面代码可能产生意外插入：

```cpp
std::map<int, int> mp;
if (mp[10] == 0) {
    ...
}
```

<details><summary>参考答案</summary>

`mp[10]` 在 key=10 不存在时，会自动插入 `{10, 0}`。因此这个判断不只是查询，还修改了容器。若只想检查存在性，应使用 `mp.find(10)`、`mp.count(10)`，或 C++20 的 `mp.contains(10)`。

</details>

### 7. 易错陷阱题

为什么 C++ 标准库没有给 `vector` 提供 `push_front()`？

<details><summary>参考答案</summary>

因为 `vector` 底层是连续数组，头部插入会导致整体搬迁，复杂度高。CS106L 强调 C++ 倾向于不提供容易让人误以为“高效”的接口。若确实需要高效头插，应考虑 `deque`。

</details>
