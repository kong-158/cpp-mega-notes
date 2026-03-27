# 05 Heap & Priority Queue：堆、优先队列与完全二叉树应用

> 对应教材主线：完全二叉树的顺序存储、最大堆 / 最小堆、堆的插入删除、建堆与 heap sort。  
> 本节目标：理解“局部有序”与“全局排序”的区别，掌握 heap 的上滤下滤机制，以及 priority queue 的典型用途。

---

## 模块一：正文讲解

在很多问题里，我们不需要每次都拿到“整个序列有序”的结果，而只需要快速得到“当前最小值”或“当前最大值”。例如任务调度、Dijkstra、Huffman、Top K 问题，都关心“最高优先级元素”是谁。这时使用 BST 虽然可以做到 `O(log n)` 查找和删除，但实现更复杂；而 **heap** 则专门为了“快速取极值”而设计。

### 1. 什么是堆

堆（heap）通常指二叉堆，即满足两条性质的完全二叉树：

1. **结构性质**：它是完全二叉树  
2. **堆序性质**：
   - max heap：父结点值不小于孩子  
   - min heap：父结点值不大于孩子  

#### ASCII 图示：最大堆

```text
        50
      /    \
    30      40
   /  \    /  \
 10   20  35   25
```

注意：heap 并不要求像 BST 那样“左边都小，右边都大”。它只保证父子之间满足优先级关系。因此 heap 的 inorder 遍历不一定有序。

### 2. 为什么完全二叉树适合顺序存储

因为完全二叉树几乎没有空洞，用数组存储非常紧凑。若根下标为 1：

- 左孩子 `2i`  
- 右孩子 `2i + 1`  
- 父结点 `i / 2`  

```cpp
#include <iostream>
using namespace std;

class MaxHeap {
private:
    int* data;       // 从下标 1 开始存储
    int size;
    int capacity;

public:
    MaxHeap(int cap = 100) {
        data = new int[cap + 1];
        size = 0;
        capacity = cap;
    }

    ~MaxHeap() {
        delete[] data;
    }
};
```

### 3. 插入：上滤（percolate up）

插入新元素时，先把它放到完全二叉树最后一个位置，再不断与父结点比较，若违反堆序就交换，这一过程称为上滤。

```cpp
bool insert(int value) {
    if (size == capacity) {
        return false;
    }

    int hole = ++size;              // 先放到最后一个位置
    while (hole > 1 && value > data[hole / 2]) {
        data[hole] = data[hole / 2]; // 父结点下移
        hole /= 2;
    }
    data[hole] = value;             // 找到合适位置放入
    return true;
}
```

#### ASCII 图示：插入 45 的上滤过程

```text
插入前：
        50
      /    \
    30      40
   /  \    /
 10   20  35

先放到底层末尾：
        50
      /    \
    30      40
   /  \    / \
 10   20  35  45

45 > 40，交换：
        50
      /    \
    30      45
   /  \    / \
 10   20  35  40
```

#### 代码解析

由于完全二叉树高度为 `O(log n)`，最多只需沿根路径向上移动，所以插入复杂度为 `O(log n)`。

### 4. 删除堆顶：下滤（percolate down）

删除最大堆堆顶时，不能简单删根，因为完全二叉树结构要保持完整。标准做法是：

1. 取出根结点作为答案  
2. 把最后一个元素放到根  
3. 不断与较大的孩子比较并下移，直到恢复堆序  

```cpp
bool deleteMax(int& removed) {
    if (size == 0) {
        return false;
    }

    removed = data[1];
    int last = data[size--];

    int hole = 1;
    while (hole * 2 <= size) {
        int child = hole * 2;

        if (child + 1 <= size && data[child + 1] > data[child]) {
            ++child;                // 选两个孩子中更大的一个
        }

        if (data[child] > last) {
            data[hole] = data[child];
            hole = child;
        } else {
            break;
        }
    }

    data[hole] = last;
    return true;
}
```

#### ASCII 图示：删除堆顶

```text
删除前：
        50
      /    \
    30      45
   /  \    / \
 10   20  35  40

最后元素 40 补到根：
        40
      /    \
    30      45
   /  \    /
 10   20  35

40 与较大孩子 45 比较，下滤：
        45
      /    \
    30      40
   /  \    /
 10   20  35
```

#### 易错点

1. 删除时比较错了孩子，应该选优先级更高的那个孩子。  
2. 少写 `size--` 或位置更新错误。  
3. 误把 heap 删除写成 BST 删除。  

### 5. Build Heap：自底向上建堆

若有 `n` 个元素，最直接的方法是逐个插入，复杂度 `O(n log n)`。但教材还会讲更高效的自底向上建堆：从最后一个非叶结点开始，依次执行下滤。

```cpp
void percolateDown(int hole) {
    int temp = data[hole];
    while (hole * 2 <= size) {
        int child = hole * 2;
        if (child + 1 <= size && data[child + 1] > data[child]) {
            ++child;
        }
        if (data[child] > temp) {
            data[hole] = data[child];
            hole = child;
        } else {
            break;
        }
    }
    data[hole] = temp;
}

void buildHeap() {
    for (int i = size / 2; i >= 1; --i) {
        percolateDown(i);
    }
}
```

#### 代码解析

虽然看似每个结点都可能下滤 `O(log n)`，但总体复杂度是 `O(n)`，这也是堆章节常见理论题。

### 6. Heap Sort

heap sort 的思想是：

1. 先把数组建成最大堆  
2. 堆顶就是当前最大值，与末尾交换  
3. 缩小堆范围，对根做下滤  
4. 重复直到有序  

```cpp
#include <iostream>
using namespace std;

void heapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) {
        largest = left;
    }
    if (right < n && arr[right] > arr[largest]) {
        largest = right;
    }

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; --i) {
        heapify(arr, n, i);
    }

    for (int i = n - 1; i > 0; --i) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}
```

#### 代码解析

建堆 `O(n)`，之后做 `n-1` 次删除堆顶，每次 `O(log n)`，总复杂度 `O(n log n)`。空间上可原地排序，辅助空间较低。

### 7. Priority Queue：堆的抽象应用

优先队列不是按进入先后取元素，而是总先取优先级最高（或最低）的元素。heap 正是实现 priority queue 的经典方式。

典型应用：

- 操作系统任务调度  
- Dijkstra / Prim  
- Top K 问题  
- Huffman tree 构造  

### 各操作时间复杂度总览表

| 结构 / 操作 | get top | insert | delete top | build heap | search arbitrary |
|---|---:|---:|---:|---:|---:|
| Heap | `O(1)` | `O(log n)` | `O(log n)` | `O(n)` | `O(n)` |
| Priority Queue（heap 实现） | `O(1)` | `O(log n)` | `O(log n)` | `O(n)` 初始化 | `O(n)` |

---

## 模块二：应试考点

### 1. 期末常见考法

1. 给定数组，画出对应完全二叉树并判断是否满足 heap。  
2. 手写插入后的上滤过程。  
3. 手写删除堆顶后的下滤过程。  
4. 说明 build heap 为什么不是 `O(n log n)`。  
5. 比较 heap 与 BST 的不同应用场景。  

### 2. 复杂度推导套路

- 堆的单次上滤 / 下滤复杂度都与树高成正比，为 `O(log n)`。  
- 取堆顶不需要调整，直接访问根，因此 `O(1)`。  
- Build heap 是教材很喜欢考的“反直觉点”：结论是 `O(n)`。  

### 3. 手写代码评分关键步骤

- 顺序存储下标关系要写对：`left = 2i`、`right = 2i+1`（若从 1 开始）。  
- 下滤时必须选择两个孩子中优先级更高的一个。  
- 删除堆顶不能破坏完全二叉树结构，必须用最后一个元素补根。  

### 4. 易混淆概念对比

| 易混点 | 正确理解 |
|---|---|
| Heap vs BST | heap 只保证父子优先级；BST 保证左小右大 |
| Heap vs 完全排序 | heap 顶部最优，不代表整体有序 |
| Build heap vs 逐个插入 | 前者 `O(n)`，后者 `O(n log n)` |
| Priority queue vs 普通 queue | 前者按优先级出队，后者按进入顺序出队 |

---

## 模块三：课程融合注记

- **与 SJTU 程序设计（C++）的关系**：heap 实现主要依赖数组、下标运算、循环与函数封装。  
- **与 CS106B 的关系**：优先队列是图算法和贪心算法的关键工具，Dijkstra、A*、Huffman 都离不开它。  
- **与 CS106L 的关系**：STL 中 `std::priority_queue<T>` 正是堆的经典接口封装。理解 heap 后，就能看懂为什么 `top()` 是 `O(1)`、`push()`/`pop()` 是 `O(log n)`。  
- **与 SJTU 数据结构教材后续的关系**：堆不仅是一个结构，更是排序、最优选择和图算法的基础组件。  

STL 对应关系：

| 本章结构 | STL 对应 |
|---|---|
| Max / Min Heap | `std::priority_queue<T>`（默认最大堆） |
| 自定义优先级 | `priority_queue<T, vector<T>, Compare>` |

---

## 模块四：检测题目

### 1. 概念辨析题

堆是否要求像 BST 一样满足“左子树所有值小于根，右子树所有值大于根”？

<details><summary>参考答案</summary>

不要求。堆只要求父结点与孩子结点之间满足堆序性质，例如最大堆中父结点不小于孩子。左右子树之间没有 BST 那种全局大小关系。

</details>

### 2. 手写代码题

写出最大堆中插入元素时上滤的核心循环逻辑。

<details><summary>参考答案</summary>

```cpp
int hole = ++size;
while (hole > 1 && value > data[hole / 2]) {
    data[hole] = data[hole / 2];
    hole /= 2;
}
data[hole] = value;
```

</details>

### 3. 复杂度分析题

说明 heap 插入操作的时间复杂度，并写出理由。

<details><summary>参考答案</summary>

插入后最多沿根路径向上移动一层一层调整，调整次数不超过完全二叉树高度，而高度为 `O(log n)`，因此插入复杂度为 `O(log n)`。

</details>

### 4. 输出预测题

一个最大堆数组（从下标 1 开始）为：`[_, 50, 30, 40, 10, 20, 35]`。插入 `45` 后，根结点和其右孩子分别是什么？

<details><summary>参考答案</summary>

插入 45 后会先放在末尾，再与父结点 40 比较并上滤，得到根仍为 `50`，右孩子变为 `45`。

</details>

### 5. 综合应用题

为什么 priority queue 适合任务调度问题？

<details><summary>参考答案</summary>

因为任务调度通常不是按到达先后执行，而是按优先级选择当前最重要任务。priority queue 能高效维护“谁的优先级最高”，支持快速取出下一项任务。

</details>

### 6. 易错陷阱题

判断：堆中查找任意指定值的复杂度是 `O(log n)`。

<details><summary>参考答案</summary>

错误。heap 只保证堆顶最优，不保证任意结点间有全局有序关系，因此查找任意指定值通常仍需要扫描大量结点，复杂度是 `O(n)`。

</details>

### 7. 建堆题

逐个插入建堆与自底向上建堆的复杂度分别是什么？

<details><summary>参考答案</summary>

逐个插入建堆：`O(n log n)`；自底向上建堆：`O(n)`。

</details>

### 8. 对比题

若一个系统需要频繁“取最小值并删除最小值”，更适合用排序数组还是最小堆？

<details><summary>参考答案</summary>

若还要频繁插入新元素，最小堆更适合，因为插入和删除最小值都能保持 `O(log n)`；排序数组虽然取最小值可 `O(1)`，但插入通常要移动元素，代价为 `O(n)`。

</details>