# 02 Arrays & Linked Lists：顺序表、链表与线性表实现思想

> 对应教材主线：线性表、顺序存储结构、链式存储结构，以及插入删除等基本操作的实现。  
> 本节目标：掌握线性表的逻辑结构与两大实现方案，理解“随机访问 vs 动态插删”的本质权衡。

---

## 模块一：正文讲解

线性表（linear list）是最基础的数据结构之一。它的逻辑特征很简单：元素之间是一对一的线性关系，除了第一个元素没有前驱、最后一个元素没有后继，其余元素都恰好有一个前驱和一个后继。教材强调：**逻辑结构相同，不代表存储结构相同**。同样是线性表，可以用顺序存储（array / sequential list），也可以用链式存储（linked list）。

### 1. 顺序表：用连续内存表达线性关系

顺序表的核心思想是：把线性表中的元素放在一段连续的存储空间中。只要知道起始地址和元素大小，就能立刻计算出任意下标元素的位置，因此支持高效随机访问。

#### ASCII 图示：顺序表结构

```text
index:  0    1    2    3    4
       +----+----+----+----+----+
data:  | 12 | 25 | 37 | 48 | 59 |
       +----+----+----+----+----+
连续存放，地址相邻
```

下面给出一个简化的顺序表实现：

```cpp
#include <iostream>
using namespace std;

class SeqList {
private:
    int* data;          // 指向动态数组
    int capacity;       // 当前最多可容纳多少元素
    int length;         // 当前实际元素个数

public:
    SeqList(int cap = 10) {
        capacity = cap;
        length = 0;
        data = new int[capacity];
    }

    ~SeqList() {
        delete[] data;
    }

    bool insert(int pos, int value) {
        // pos 的合法范围是 [0, length]
        if (pos < 0 || pos > length || length == capacity) {
            return false;
        }

        // 从后往前搬移元素，为插入位置腾空间
        for (int i = length; i > pos; --i) {
            data[i] = data[i - 1];
        }

        data[pos] = value;
        ++length;
        return true;
    }

    bool remove(int pos) {
        if (pos < 0 || pos >= length) {
            return false;
        }

        // 从删除位置开始，把后面的元素整体前移
        for (int i = pos; i < length - 1; ++i) {
            data[i] = data[i + 1];
        }

        --length;
        return true;
    }

    int get(int pos) const {
        return data[pos];   // 为简化展示，省略越界检查
    }

    int size() const {
        return length;
    }
};
```

#### 代码解析

这个实现里最关键的不是语法，而是“为什么插入删除慢”。因为顺序表要保持连续存储，一旦在中间插入或删除，后面的元素就必须整体搬移。  
例如在位置 2 插入一个数：

```text
插入前：
[10][20][30][40][50]

在 2 号位置插入 99：
       ↓
[10][20][  ][30][40][50]   <- 先整体后移

插入后：
[10][20][99][30][40][50]
```

因此：

- 随机访问：`O(1)`
- 按值查找：`O(n)`
- 中间插入：`O(n)`
- 中间删除：`O(n)`

#### 易错点

1. 把数组下标访问误以为是 `O(n)`。  
2. 忘记插入前先判断容量、位置是否合法。  
3. 元素搬移方向写反，导致数据覆盖。  
4. 删除后忘记更新 `length`。  

### 2. 动态顺序表与扩容思想

现代 C++ 里的 `vector` 本质上就是动态顺序表。静态数组容量固定，而动态顺序表可以在空间不够时申请更大的新空间，把旧元素复制过去。

```cpp
#include <iostream>
using namespace std;

class DynamicSeqList {
private:
    int* data;
    int capacity;
    int length;

    void expand() {
        int newCapacity = capacity * 2;
        int* newData = new int[newCapacity];

        for (int i = 0; i < length; ++i) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    DynamicSeqList(int cap = 4) : capacity(cap), length(0) {
        data = new int[capacity];
    }

    ~DynamicSeqList() {
        delete[] data;
    }

    void pushBack(int value) {
        if (length == capacity) {
            expand();   // 满了就扩容
        }
        data[length++] = value;
    }
};
```

#### 代码解析

虽然某一次扩容可能要复制 `O(n)` 个元素，但不是每次插入都扩容，因此尾插的**摊还复杂度**仍然是 `O(1)`。这也是 CS106L 中 `vector::push_back` 的重要直觉来源。

### 3. 单链表：用指针表达前后关系

链表的核心思想是：元素不必连续存放，而是让每个结点保存数据和“下一个结点”的地址。这样逻辑上的前后关系由指针维护，而不是由物理地址连续性保证。

#### ASCII 图示：单链表结构

```text
head
 |
 v
+------+------+    +------+------+    +------+------+
| data | next | -> | data | next | -> | data | NULL |
+------+------+    +------+------+    +------+------+
```

代码示例如下：

```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;        // 当前结点保存的数据
    Node* next;      // 指向下一个结点

    Node(int value, Node* nxt = nullptr) : data(value), next(nxt) {}
};

class SinglyLinkedList {
private:
    Node* head;

public:
    SinglyLinkedList() : head(nullptr) {}

    ~SinglyLinkedList() {
        Node* cur = head;
        while (cur != nullptr) {
            Node* temp = cur;
            cur = cur->next;
            delete temp;
        }
    }

    void pushFront(int value) {
        head = new Node(value, head);   // 新结点直接接到表头
    }

    bool insertAfter(int target, int value) {
        Node* cur = head;
        while (cur != nullptr) {
            if (cur->data == target) {
                cur->next = new Node(value, cur->next);
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    bool removeFirst(int value) {
        if (head == nullptr) {
            return false;
        }

        if (head->data == value) {
            Node* temp = head;
            head = head->next;
            delete temp;
            return true;
        }

        Node* cur = head;
        while (cur->next != nullptr && cur->next->data != value) {
            cur = cur->next;
        }

        if (cur->next == nullptr) {
            return false;
        }

        Node* temp = cur->next;
        cur->next = temp->next;
        delete temp;
        return true;
    }
};
```

#### 代码解析

链表的优点是插入删除灵活。若已经拿到目标位置前驱结点，那么插入只需要改两条指针：

```text
插入前： A -> B -> C
在 B 后插入 X

步骤1：X.next = B.next
步骤2：B.next = X

插入后： A -> B -> X -> C
```

对应删除也是修改指针跳过某结点。

#### 易错点

1. 删除结点时忘记 `delete`，造成内存泄漏。  
2. 改指针顺序错误，导致链断掉。  
3. 漏掉头结点删除的特殊情况。  
4. 误以为链表查找是 `O(1)`，实际上仍要线性遍历。  

### 4. 带头结点链表

教材中常用“head node / dummy node”简化边界处理。带头结点时，真正第一个数据结点是 `head->next`，这样在表头插入、删除时可以统一到一般情况，代码更整齐。

```text
dummy -> 10 -> 20 -> 30 -> NULL
```

考试中若手写链表操作，使用头结点通常更稳，不容易漏掉“空表”和“删首元结点”的特判。

### 5. 双向链表与循环链表

虽然最基础的是单链表，但教材还会讲到：

- **doubly linked list**：每个结点同时有 `prev` 和 `next`，便于双向遍历。  
- **circular linked list**：尾结点不指向 `NULL`，而是回到头部，适合循环访问场景。  

#### ASCII 图示：循环链表

```text
head -> A -> B -> C
 ^              |
 |--------------|
```

### 6. 顺序表与链表的本质对比

| 对比项 | 顺序表 | 链表 |
|---|---|---|
| 存储方式 | 连续内存 | 非连续内存，靠指针连接 |
| 随机访问 | `O(1)` | `O(n)` |
| 中间插删 | `O(n)` | 已定位后 `O(1)` |
| 空间利用 | 容量可能预留浪费 | 指针域有额外开销 |
| Cache 友好性 | 好 | 较差 |
| 实现难度 | 较低 | 指针操作更易错 |

教材要你真正理解的不是“谁更好”，而是：**不同结构优化的是不同操作**。这正是后续所有数据结构设计的总原则。

### 各操作时间复杂度总览表

| 操作 | Sequential List | Singly Linked List |
|---|---:|---:|
| 按下标访问第 `i` 个元素 | `O(1)` | `O(n)` |
| 按值查找 | `O(n)` | `O(n)` |
| 表尾插入 | 空位足够时 `O(1)` | 若有尾指针可 `O(1)`，否则 `O(n)` |
| 中间插入 | `O(n)` | 已知前驱时 `O(1)` |
| 删除 | `O(n)` | 已知前驱时 `O(1)` |
| 额外空间开销 | 低 | 每结点多一个指针 |

---

## 模块二：应试考点

线性表是 SJTU 数据结构期末中最稳定的命题来源之一，因为它既能考概念，也能考实现细节。

### 1. 期末常见考法

1. 写出顺序表插入 / 删除算法。  
2. 手写单链表结点插入、删除、查找。  
3. 比较顺序表与链表在不同场景下的优劣。  
4. 分析含头结点与不含头结点的代码差异。  
5. 输出预测题：若若干指针操作顺序不同，会发生什么。  

### 2. 复杂度推导套路

- 顺序表中间插入：关键是后移元素次数，最坏 `n` 级。  
- 链表插入删除：若已知结点位置，本质是常数次指针修改，为 `O(1)`。  
- 但若题目要求“按序号找到位置再操作”，查找过程不可漏算，总代价常为 `O(n)`。  

### 3. 手写代码评分关键步骤

- 顺序表插入时，**从后往前搬移** 是评分点。  
- 链表插入时，通常要求先申请新结点，再正确连接 `next`。  
- 删除时必须保留待删结点指针，连链后再释放内存。  
- 头结点 / 首元结点要分清。很多丢分点都在这里。  

### 4. 易混淆概念对比

| 易混点 | 正确理解 |
|---|---|
| 数组 vs 顺序表 | 数组是底层存储工具，顺序表是抽象数据结构实现 |
| 链表插入 `O(1)` | 前提是已定位前驱，不是“任何时候都 `O(1)`” |
| 头结点 vs 头指针 | 头结点是实际结点，头指针只是变量 |
| 单链表删除当前结点 | 通常需要其前驱结点，否则不便直接删除 |

---

## 模块三：课程融合注记

- **与 SJTU 程序设计（C++）的关系**：数组、指针、动态内存、类封装，都是本章实现的直接语法基础。不会 `new` / `delete`、不会指针，就不可能真正写出链表。  
- **与 CS106L 的关系**：顺序表对应 `vector`，双向链表对应 `list`。CS106L 会进一步讨论 iterator、RAII、拷贝控制、move semantics，使你理解为什么真实工程里不手搓裸指针链表。  
- **与 CS106B 的关系**：linked structure 是该课的重要主线，后续 stack、queue、tree、graph 都会通过结点和指针组织起来。很多链表题也常以递归或 pointer manipulation 形式出现。  
- **与 SJTU 数据结构后续章节的关系**：栈、队列、树都能看作线性表 / linked structure 思想的延伸。链式栈、链式队列本质就是受限操作的链表。  

---

## 模块四：检测题目

### 1. 概念辨析题

顺序表和链表的逻辑结构是否相同？它们的主要区别是什么？

<details><summary>参考答案</summary>

逻辑结构相同，都是线性表；主要区别在于存储结构不同。顺序表使用连续存储空间，链表使用非连续结点并通过指针连接。

</details>

### 2. 手写代码题

写一个单链表头插法函数 `void pushFront(Node*& head, int value)`。

<details><summary>参考答案</summary>

```cpp
void pushFront(Node*& head, int value) {
    Node* node = new Node(value);
    node->next = head;
    head = node;
}
```

</details>

### 3. 复杂度分析题

分析顺序表在第 `i` 个位置插入元素的时间复杂度，并写出推导思路。

<details><summary>参考答案</summary>

若在位置 `i` 插入，则原位置 `i` 到 `n-1` 的元素都要后移，最坏情况下需移动约 `n` 个元素，因此时间复杂度为 `O(n)`。推导关键是统计搬移元素次数，而不是只看赋值语句的常数因子。

</details>

### 4. 输出预测题

写出下列代码最终链表内容：

```cpp
Node* head = nullptr;
pushFront(head, 3);
pushFront(head, 2);
pushFront(head, 1);
```

<details><summary>参考答案</summary>

头插法每次把新结点接到表头，因此最终链表为：

```text
1 -> 2 -> 3 -> NULL
```

</details>

### 5. 综合应用题

若一个应用需要频繁在中间位置插入和删除元素，但很少随机访问，应选择顺序表还是链表？请说明理由。

<details><summary>参考答案</summary>

更适合链表。因为链表在已定位位置后可通过修改指针实现 `O(1)` 插删，而顺序表中间插删需要大量元素搬移，代价较高。若随机访问很少，则链表的访问劣势影响不大。

</details>

### 6. 易错陷阱题

判断：链表插入元素的时间复杂度总是 `O(1)`。

<details><summary>参考答案</summary>

错误。只有在已经定位到插入位置前驱结点时，插入才是 `O(1)`。如果需要先从头遍历寻找位置，查找过程需要 `O(n)`。

</details>

### 7. 代码改错题

指出下面删除首结点代码的问题：

```cpp
head = head->next;
delete head;
```

<details><summary>参考答案</summary>

问题是先把 `head` 后移，再删除的是新头结点，而原首结点丢失，造成逻辑错误和内存泄漏。正确写法：

```cpp
Node* temp = head;
head = head->next;
delete temp;
```

</details>

### 8. 结构设计题

为什么带头结点的链表在实现插入删除时更方便？

<details><summary>参考答案</summary>

因为带头结点后，表头插入和删除可以统一到“一般前驱结点操作”的形式，减少空表和首元结点特判，代码更整齐，出错概率更低。

</details>