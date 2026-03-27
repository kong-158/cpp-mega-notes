# 04 Iterators & Algorithms：从“容器中心”转向“区间中心”

> 参考覆盖：CS106L `WL6_Iterators`、`WL8_Functions` 中对 STL algorithms 的引入。  
> 本节核心：理解 **iterator 是连接容器与算法的中间层**，而 STL 算法的真正输入不是“容器类型”，而是“区间 `[first, last)` + 可调用对象”。

---

## 模块一：正文讲解

### 1. 为什么需要 iterator

如果只看 `vector`，我们似乎可以用下标遍历；但 `set`、`map`、`list` 并不支持下标访问。于是问题出现：**能否用统一方式遍历所有容器？**

CS106L 给出的答案是 iterator。它像一个“claw（抓手）”，负责指向当前元素、移动到下一个元素、判断是否到达终点。

定义上，iterator 是一种对象，它抽象了“遍历容器中元素位置”的能力。常见基本操作包括：

- `begin()`：指向第一个元素；
- `end()`：指向尾后位置；
- `++it`：前进到下一个位置；
- `*it`：解引用，访问当前位置元素；
- `it != other`：比较位置是否相同。

```cpp
#include <iostream>
#include <set>

int main() {
    std::set<int> s{3, 1, 4, 1, 5, 9};

    for (auto it = s.begin(); it != s.end(); ++it) {
        // *it 取得当前位置元素
        std::cout << *it << ' ';
    }
    std::cout << std::endl;
}
```

代码解析：

- `s.begin()` 得到一个迭代器；
- `++it` 沿着容器定义好的顺序移动；
- `s.end()` 不是最后一个元素，而是“最后一个元素后面的位置”；
- 所以不能解引用 `end()`。

易错点：

- 把 `end()` 当成尾元素；
- 在 `it == end()` 时仍然 `*it`，这是未定义行为。

---

### 2. 为什么推荐 `++it` 而不是 `it++`

CS106L 提到 prefix increment 一般更快。原因不是玄学，而是语义差异：

- `++it`：先自增，再返回自增后的对象引用；
- `it++`：需要保留旧值副本，再自增，最后返回旧副本。

对复杂迭代器类型来说，后置自增可能产生额外复制。

```cpp
for (auto it = s.begin(); it != s.end(); ++it) {
    // 推荐写法
}
```

易错点：

- 觉得两者完全等价；
- 在性能敏感泛型代码中习惯性使用 `it++`。

---

### 3. 迭代 map：元素其实是 pair

CS106L 专门用 `map` 说明：迭代器解引用后得到的并不总是单个值。`std::map<K, V>` 中，`*it` 的类型是 `std::pair<const K, V>`。

```cpp
#include <iostream>
#include <map>

int main() {
    std::map<int, int> mp{{1, 2}, {3, 4}};

    for (auto it = mp.begin(); it != mp.end(); ++it) {
        // (*it).first 是 key，(*it).second 是 value
        std::cout << (*it).first << ":" << (*it).second << std::endl;
    }
}
```

更常见的是箭头写法：

```cpp
std::cout << it->first << ":" << it->second << std::endl;
```

这本质上等价于 `(*it).first`。

若使用 C++17，还可以结合 structured binding：

```cpp
for (const auto& [key, value] : mp) {
    std::cout << key << ":" << value << std::endl;
}
```

易错点：

- 误以为 `map` 迭代器解引用后直接得到 value；
- 修改 `it->first`，但 key 是 `const`，不允许改。

---

### 4. range-based for 背后也是 iterator

CS106L 说明了：for-each loop 并不是新机制，而是 iterator 的语法糖。

```cpp
#include <iostream>
#include <vector>

int main() {
    std::vector<int> vec{1, 2, 3};

    for (const auto& elem : vec) {
        std::cout << elem << ' ';
    }
    std::cout << std::endl;
}
```

等价思想上接近：

```cpp
for (auto it = vec.begin(); it != vec.end(); ++it) {
    const auto& elem = *it;
    ...
}
```

为什么常写 `const auto& elem`？

- `const`：避免误改；
- `&`：避免复制大对象；
- `auto`：让编译器推导具体元素类型。

易错点：

- 写成 `for (auto elem : vec)`，导致每次复制；
- 想在 range-for 里改容器结构（插入/删除当前容器），可能使迭代失效。

---

### 5. iterator categories：不同能力的迭代器

CS106L 提到，不是所有 iterator 都一样强。至少要理解以下层次：

- **Input iterator**：可读；
- **Output iterator**：可写；
- **Forward iterator**：可多次前向遍历；
- **Bidirectional iterator**：支持 `--`；
- **Random access iterator**：支持 `it + n`、`it[n]` 等。

例如：

- `vector` / `deque` 迭代器通常是 random access；
- `list` / `set` / `map` 通常不是 random access；
- 流迭代器更弱，常常只适合单次读取。

这解释了为什么有的算法能用于所有容器，有的算法只能用于部分容器。例如 `std::sort` 需要 random access iterator，因此不能直接对 `std::list` 使用。

易错点：

- 误以为所有容器都能 `it + 3`；
- 在 `set` 迭代器上做减法或索引。

---

### 6. STL algorithms：面向区间 `[first, last)`

CS106L 强调：STL 算法不是“某个容器的方法”，而是独立模板函数，操作的是**迭代器区间**。

典型例子是 `std::find`：

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> pi{3, 1, 4, 1, 5, 9};

    auto it = std::find(pi.begin(), pi.end(), 5);
    if (it != pi.end()) {
        std::cout << "Found: " << *it << std::endl;
    }
}
```

底层思想：

- 算法只关心 `[begin, end)` 这一段元素；
- 不关心底层容器是 vector、list 还是 string；
- 因此复用性极强。

这和“把容器直接传给函数”相比，更符合泛型编程思想。

---

### 7. `std::count_if`、`std::all_of` 与谓词

CS106L 从 concept lifting 出发，把“计数某个值”推广成“计数满足某条件的元素”，这正对应 STL 的 `count_if`。

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> nums{1, 2, 3, 4, 5, 6};

    int evenCount = std::count_if(nums.begin(), nums.end(),
        [](int x) {
            return x % 2 == 0;
        }
    );

    std::cout << evenCount << std::endl; // 3
}
```

`std::all_of` 也是非常常见的表达：

```cpp
bool allPositive = std::all_of(nums.begin(), nums.end(),
    [](int x) {
        return x > 0;
    }
);
```

底层原理：

- 算法模板接收一个可调用对象 `pred`；
- 每遍历一个元素就调用 `pred(*it)`；
- 这使得算法逻辑与具体判断逻辑解耦。

易错点：

- 传入的谓词修改外部状态却没有意识到副作用；
- 容器元素类型与谓词参数类型不匹配。

---

### 8. `std::sort`、`std::search`、`std::distance`

STL 算法里再掌握几个高频工具，就能明显提升解题表达力。

#### `std::sort`

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> nums{4, 1, 3, 2};
    std::sort(nums.begin(), nums.end());

    for (int x : nums) std::cout << x << ' '; // 1 2 3 4
}
```

注意：它要求 random access iterator，所以可用于 `vector`、`deque`，但不能直接用于 `set` 或 `list`。

#### `std::search`

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> a{1, 2, 3, 4, 5};
    std::vector<int> b{3, 4};

    auto it = std::search(a.begin(), a.end(), b.begin(), b.end());
    std::cout << std::distance(a.begin(), it) << std::endl; // 2
}
```

#### `std::distance`

用于计算两个迭代器之间的“逻辑距离”。

易错点：

- 把 `distance` 误当成对所有容器都 O(1)；对非随机访问迭代器可能是 O(n)；
- 对 `sort` 的容器要求不清楚。

---

## 模块二：深度拓展

### 1. 工程中的应用场景

#### 算法与容器解耦

工程中一个函数若写成：

```cpp
template <typename It>
void normalize(It first, It last);
```

就比写死 `std::vector<int>&` 更灵活。调用方可以传 vector、deque、string 的局部区间，甚至只处理“后半段”。

#### 局部区间操作

例如只对数组后半部分排序：

```cpp
std::sort(v.begin() + v.size() / 2, v.end());
```

这正是 `[first, last)` 设计的威力。

#### 测试友好

若算法只接收 iterator 区间，测试时可传小容器、子区间、mock 数据，复用性极高。

---

### 2. C++ 标准演进

- **C++11**：lambda 让 STL algorithms 真正进入日常使用；
- **C++14**：泛型 lambda 使谓词更简洁；
- **C++17**：并行算法、结构化绑定进一步提升算法表达；
- **C++20**：ranges 登场，算法从“迭代器区间”进一步升级为“范围对象 + views”。

可以把传统 STL algorithms 看成 ranges 之前的核心基础，CS106L 打的正是这个基础。

---

### 3. 与 Python / Java 的对比理解

#### 对比 Python

- Python 中 `for x in container` 更像 range-for；
- `itertools`、`filter`、`map`、`all`、`any` 类似 STL algorithms 的高阶思想；
- 但 Python 很少显式暴露 iterator category 这种性能层语义。

#### 对比 Java

- Java 有 `Iterator` 接口，但算法更多依附于集合类或 Stream API；
- C++ STL 更强调“算法与容器分离”；
- Java Stream 更像 C++20 ranges，而不是传统 STL algorithms。

---

## 模块三：课程融合注记

### 1. CS106L 的 STL 如何对应 SJTU 数据结构手写实现

SJTU 数据结构更常写“遍历链表/树”的显式指针循环；CS106L 告诉你：当底层结构被封装后，外部遍历接口可以统一成 iterator。这本质上是把“遍历逻辑”从具体节点指针操作中抽象出来。

### 2. 现代特性如何让 CS106B 算法写法更简洁

CS106B 算法题若熟练使用：

- `find` 查找；
- `count_if` 条件统计；
- `all_of` / `any_of` 逻辑判定；
- `sort` + lambda 定制比较；

很多题目会从“写一长段循环”变成“一句表达意图”。这不是偷懒，而是提高抽象层级。

### 3. 模板 / 泛型如何扩展 SJTU OOP 思维

iterator + algorithm 的组合，本质上说明：**真正高复用的接口不一定是成员函数**。面向对象强调“对象携带行为”；STL 则展示了另一种力量：对象提供统一访问协议（iterator），算法作为外部泛型函数工作。这是现代 C++ 非常重要的设计观。

---

## 模块四：检测题目

### 1. 概念辨析题

为什么 `end()` 不能被解引用？

<details><summary>参考答案</summary>

因为 `end()` 表示的是“尾后位置”，只用于作为终止标记，不对应任何实际元素。对 `end()` 解引用属于未定义行为。

</details>

### 2. 手写代码题

不用 range-for，写代码遍历 `std::set<int>` 并输出所有元素。

<details><summary>参考答案</summary>

```cpp
#include <iostream>
#include <set>

void printSet(const std::set<int>& s) {
    for (auto it = s.begin(); it != s.end(); ++it) {
        std::cout << *it << ' ';
    }
    std::cout << std::endl;
}
```

</details>

### 3. 复杂度分析题

对 `std::vector<int>` 长度为 `n` 的区间执行 `std::find(begin, end, x)`，时间复杂度是多少？若容器换成 `std::set<int>`，标准 `find` 算法复杂度又是多少？

<details><summary>参考答案</summary>

`std::find` 是通用线性扫描算法，不利用 set 的树结构，因此复杂度仍是 O(n)。若想利用 set 的有序结构，应调用成员函数 `s.find(x)`，其复杂度通常是 O(log n)。

</details>

### 4. 输出预测题

下面程序输出什么？

```cpp
#include <iostream>
#include <map>
using namespace std;

int main() {
    map<int, int> mp{{1, 2}, {3, 4}};
    auto it = mp.begin();
    cout << it->first << ',' << it->second << endl;
    ++it;
    cout << it->first << ',' << it->second << endl;
}
```

<details><summary>参考答案</summary>

输出：

```cpp
1,2
3,4
```

map 按 key 升序存储。

</details>

### 5. 综合应用题

解释为什么 STL 算法普遍设计成接收 `[first, last)`，而不是直接接收整个容器。

<details><summary>参考答案</summary>

因为这样更泛化：

1. 不依赖具体容器类型；
2. 可以只处理容器的子区间；
3. 同一算法可复用于 vector、list、string、deque 等不同容器；
4. 与泛型编程和 iterator 抽象天然兼容。

</details>

### 6. 易错陷阱题

为什么下面代码是错的？

```cpp
std::set<int> s{1, 2, 3};
auto it = s.begin();
std::cout << it[1] << std::endl;
```

<details><summary>参考答案</summary>

因为 `std::set` 的迭代器不是 random access iterator，不支持 `it[n]` 或 `it + n`。只能使用 `++it` 前进。

</details>

### 7. 易错陷阱题

为什么在泛型循环里通常推荐 `++it` 而不是 `it++`？

<details><summary>参考答案</summary>

`it++` 需要构造旧值副本再返回，可能有额外开销；`++it` 直接自增并返回引用，通常更高效，尤其对复杂迭代器类型更明显。

</details>
