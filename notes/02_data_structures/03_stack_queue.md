# 03 Stack & Queue：栈、队列与受限线性表

> 对应教材主线：栈与队列的逻辑定义、顺序实现、链式实现、循环队列，以及典型应用。  
> 本节目标：掌握 LIFO / FIFO 的本质、边界条件判断、顺序与链式实现差异，并能分析相关算法复杂度。

---

## 模块一：正文讲解

如果说线性表允许在任意合法位置进行插入删除，那么栈（stack）和队列（queue）就是在线性表基础上加了“操作限制”的特殊结构。教材特别强调：**限制不是削弱，而是为了换取更清晰的语义与更高效的实现。** 栈只允许在一端操作，体现 **Last In First Out (LIFO)**；队列一端入队、一端出队，体现 **First In First Out (FIFO)**。

### 1. 栈：后进先出

栈只有一个操作端，称为 **top**。插入叫 `push`，删除叫 `pop`，读取栈顶元素叫 `getTop`。

#### ASCII 图示：栈操作

```text
栈底
 | 
[10]
[20]
[30] <- top

push(40) 后：
[10]
[20]
[30]
[40] <- top

pop() 后：
[10]
[20]
[30] <- top
```

#### 顺序栈实现

```cpp
#include <iostream>
using namespace std;

class SeqStack {
private:
    int* data;
    int topIndex;      // 指向当前栈顶元素下标
    int capacity;

public:
    SeqStack(int cap = 100) {
        data = new int[cap];
        capacity = cap;
        topIndex = -1; // 空栈约定为 -1
    }

    ~SeqStack() {
        delete[] data;
    }

    bool isEmpty() const {
        return topIndex == -1;
    }

    bool push(int value) {
        if (topIndex == capacity - 1) {
            return false; // 栈满
        }
        data[++topIndex] = value;
        return true;
    }

    bool pop() {
        if (isEmpty()) {
            return false;
        }
        --topIndex;
        return true;
    }

    int top() const {
        return data[topIndex];
    }
};
```

#### 代码解析

顺序栈最核心的设计点，是 `topIndex` 到底表示“栈顶元素位置”还是“下一个可插入位置”。教材与不同老师写法可能不同，但考试时你必须 **前后一致**。上例里 `topIndex` 表示当前栈顶元素下标，因此空栈为 `-1`。

#### 易错点

1. 判空和判满条件写错。  
2. `push` 用 `data[topIndex++] = value` / `data[++topIndex] = value` 混乱。  
3. `top()` 未检查空栈。  

### 2. 链式栈：用链表实现栈顶操作

链栈通常把单链表表头作为栈顶，因为头插、头删都是 `O(1)`。

```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int value, Node* nxt = nullptr) : data(value), next(nxt) {}
};

class LinkedStack {
private:
    Node* topNode;

public:
    LinkedStack() : topNode(nullptr) {}

    ~LinkedStack() {
        while (topNode != nullptr) {
            Node* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
    }

    void push(int value) {
        topNode = new Node(value, topNode);
    }

    bool pop() {
        if (topNode == nullptr) {
            return false;
        }
        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;
        return true;
    }

    int top() const {
        return topNode->data;
    }
};
```

链栈与顺序栈的时间复杂度都可做到 `push/pop/top = O(1)`，主要差别在于空间管理方式：顺序栈容量固定或需扩容；链栈更灵活，但有指针额外开销。

### 3. 栈的经典应用

教材里常考三类：

1. **括号匹配**  
2. **表达式求值 / 中缀转后缀**  
3. **函数调用与递归栈**  

#### 示例：括号匹配

```cpp
#include <iostream>
#include <string>
using namespace std;

bool isMatched(const string& s) {
    char st[1000];
    int top = -1;

    for (char ch : s) {
        if (ch == '(' || ch == '[' || ch == '{') {
            st[++top] = ch;
        } else if (ch == ')' || ch == ']' || ch == '}') {
            if (top == -1) {
                return false; // 右括号多了
            }
            char open = st[top--];
            if ((open == '(' && ch != ')') ||
                (open == '[' && ch != ']') ||
                (open == '{' && ch != '}')) {
                return false;
            }
        }
    }

    return top == -1; // 最后栈空才算完全匹配
}
```

#### 代码解析

遇到左括号就压栈，遇到右括号就和当前栈顶左括号匹配。之所以用栈，是因为“最后出现的未匹配左括号”必须最先被处理，这正是 LIFO 语义。

### 4. 队列：先进先出

队列有两个端：队尾 `rear` 用于入队 `enqueue`，队头 `front` 用于出队 `dequeue`。

#### ASCII 图示：队列操作

```text
front -> [10][20][30] <- rear

enqueue(40):
front -> [10][20][30][40] <- rear

dequeue():
front -> [20][30][40] <- rear
```

### 5. 顺序队列与“假溢出”问题

最朴素的顺序队列若只让 `front`、`rear` 单向递增，会出现数组前面虽然空了但不能复用的情况，这就是假溢出。因此教材一定会讲 **circular queue**。

#### 循环队列实现

```cpp
#include <iostream>
using namespace std;

class CircularQueue {
private:
    int* data;
    int front;      // 指向队头元素位置
    int rear;       // 指向下一次入队的位置
    int capacity;   // 实际数组长度

public:
    CircularQueue(int cap = 6) {
        data = new int[cap];
        capacity = cap;
        front = 0;
        rear = 0;
    }

    ~CircularQueue() {
        delete[] data;
    }

    bool isEmpty() const {
        return front == rear;
    }

    bool isFull() const {
        return (rear + 1) % capacity == front;
    }

    bool enqueue(int value) {
        if (isFull()) {
            return false;
        }
        data[rear] = value;
        rear = (rear + 1) % capacity;
        return true;
    }

    bool dequeue() {
        if (isEmpty()) {
            return false;
        }
        front = (front + 1) % capacity;
        return true;
    }

    int getFront() const {
        return data[front];
    }
};
```

#### 代码解析

这个实现采用“牺牲一个存储单元”的策略区分队空和队满：

- 队空：`front == rear`
- 队满：`(rear + 1) % capacity == front`

这是 SJTU 期末非常高频的考点。你不但要会写，还要会解释为什么要空一个位置。

#### ASCII 图示：循环复用空间

```text
数组下标： 0   1   2   3   4
         +---+---+---+---+---+
初始：    F/R

入队三个元素后：
         +10 +20 +30 +   +   +
          F           R

出队两个后：
         +10 +20 +30 +   +   +
                  F     R

再入队两个后（回绕）：
         +50 +20 +30 +40 +   +
                  F       R
```

### 6. 链队列

链队列通常同时维护 `front` 和 `rear` 指针，从而让入队和出队都保持 `O(1)`。

```cpp
#include <iostream>
using namespace std;

struct QNode {
    int data;
    QNode* next;
    QNode(int value) : data(value), next(nullptr) {}
};

class LinkedQueue {
private:
    QNode* frontNode;
    QNode* rearNode;

public:
    LinkedQueue() : frontNode(nullptr), rearNode(nullptr) {}

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    void enqueue(int value) {
        QNode* node = new QNode(value);
        if (rearNode == nullptr) {
            frontNode = rearNode = node;
        } else {
            rearNode->next = node;
            rearNode = node;
        }
    }

    bool dequeue() {
        if (isEmpty()) {
            return false;
        }
        QNode* temp = frontNode;
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr; // 队列删空时，rear 也要置空
        }
        delete temp;
        return true;
    }
};
```

#### 易错点

1. 队列删除最后一个元素后，忘记把 `rear` 置空。  
2. 循环队列下标更新忘记 `% capacity`。  
3. 队满、队空判定条件混淆。  

### 各操作时间复杂度总览表

| 结构 / 操作 | push / enqueue | pop / dequeue | top / front | 判空 |
|---|---:|---:|---:|---:|
| 顺序栈 | `O(1)` | `O(1)` | `O(1)` | `O(1)` |
| 链栈 | `O(1)` | `O(1)` | `O(1)` | `O(1)` |
| 循环队列 | `O(1)` | `O(1)` | `O(1)` | `O(1)` |
| 链队列 | `O(1)` | `O(1)` | `O(1)` | `O(1)` |

---

## 模块二：应试考点

### 1. SJTU 期末常见考法

1. 给出顺序栈 / 循环队列代码，要求补全空缺。  
2. 问循环队列为什么要“空一个位置”。  
3. 写出若干 `push/pop` 后栈或队列中的内容。  
4. 利用栈解决括号匹配或表达式问题。  
5. 判断某个队列状态下 `front`、`rear` 的值。  

### 2. 复杂度推导套路

- 栈的操作几乎都集中在栈顶，因此是常数时间。  
- 队列如果有 `front/rear` 指针，入队出队也都是常数时间。  
- 考试中更重要的是区分“基本操作复杂度”和“应用算法复杂度”，如括号匹配需扫描整个字符串，因此总复杂度是 `O(n)`。  

### 3. 手写代码评分关键步骤

- 顺序栈：空栈、满栈边界必须先判。  
- 循环队列：`rear = (rear + 1) % capacity` 和 `front = (front + 1) % capacity` 是关键。  
- 链队列：队空时入队要同时更新 `front` 与 `rear`；删空时也要同时处理。  

### 4. 易混淆概念对比

| 易混点 | 正确理解 |
|---|---|
| 栈空 `top == 0` 吗？ | 看定义；若 `top` 表示栈顶下标，空栈常为 `-1` |
| 顺序队列 vs 循环队列 | 朴素顺序队列可能假溢出，循环队列可复用空间 |
| 队头指针的含义 | 有的实现指向队头元素，有的实现指向队头前一位置，需前后一致 |
| 递归为什么像栈 | 函数调用后进先出返回，系统调用栈就是 stack |

---

## 模块三：课程融合注记

- **与 SJTU 程序设计基础的关系**：数组、结构体、指针、类成员函数，是顺序栈 / 链栈 / 队列实现的直接语法支撑。  
- **与 CS106B 的关系**：DFS 常与 stack 思维对应，BFS 直接依赖 queue。很多迷宫、图搜索、最短步数问题，本质上都是队列分层扩展。  
- **与 CS106L 的关系**：STL 中 `stack`、`queue` 是容器适配器（container adapter），底层通常可基于 `deque` 或其他容器。理解受限线性表后，就能更好理解 STL 抽象。  
- **与后续章节的关系**：tree 的非递归遍历要用 stack，graph 的 BFS 要用 queue，topological sort 也常结合 queue。  

STL 对应关系：

| 本章结构 | STL 对应 |
|---|---|
| Stack | `std::stack<T>` |
| Queue | `std::queue<T>` |
| Circular buffer 思想 | `deque` / 手写环形数组 |

---

## 模块四：检测题目

### 1. 概念辨析题

栈和队列都属于线性结构，但它们的操作规则分别是什么？

<details><summary>参考答案</summary>

栈是后进先出（LIFO），只允许在栈顶进行插入和删除；队列是先进先出（FIFO），通常在队尾入队、队头出队。

</details>

### 2. 手写代码题

写一个顺序栈的 `bool isEmpty() const` 实现，设 `topIndex == -1` 表示空栈。

<details><summary>参考答案</summary>

```cpp
bool isEmpty() const {
    return topIndex == -1;
}
```

</details>

### 3. 复杂度分析题

使用栈完成括号匹配，若字符串长度为 `n`，请分析时间复杂度与空间复杂度，并写出理由。

<details><summary>参考答案</summary>

需要扫描整个字符串一次，因此时间复杂度为 `O(n)`。最坏情况下所有字符都是左括号，需要全部入栈，辅助空间为 `O(n)`。

</details>

### 4. 输出预测题

顺序栈初始为空，依次执行：`push(1), push(2), push(3), pop(), push(4)`，最后从栈顶到栈底的元素是什么？

<details><summary>参考答案</summary>

执行过程：

- push 1 -> [1]
- push 2 -> [1,2]
- push 3 -> [1,2,3]
- pop -> [1,2]
- push 4 -> [1,2,4]

从栈顶到栈底为：`4, 2, 1`。

</details>

### 5. 综合应用题

为什么 BFS 一般用 queue，而 DFS 常用 stack（或递归）？

<details><summary>参考答案</summary>

BFS 要按“先到先扩展”的层次顺序访问结点，因此需要 FIFO 的 queue；DFS 要优先沿当前路径不断深入，最近进入的结点要最先继续扩展，因此适合 LIFO 的 stack，递归本质上也是借助系统调用栈实现。

</details>

### 6. 易错陷阱题

循环队列中若 `front == rear`，一定表示队满吗？

<details><summary>参考答案</summary>

不一定，取决于实现约定。教材常见实现中 `front == rear` 表示队空，而通过“空一个位置”使 `(rear + 1) % capacity == front` 表示队满。

</details>

### 7. 边界条件题

链队列删除最后一个结点后，为什么必须同时把 `rear` 置为 `nullptr`？

<details><summary>参考答案</summary>

因为此时队列已经为空，如果 `rear` 仍指向已删除结点，就会形成悬空指针，后续入队或判空逻辑都可能出错。因此删空时要让 `front`、`rear` 同时置空。

</details>

### 8. 应用设计题

中缀表达式转后缀表达式时，为什么需要栈保存运算符而不是队列？

<details><summary>参考答案</summary>

因为运算符的处理具有“最近遇到、优先决定是否输出”的特点，尤其在括号与优先级比较时，需要先处理最近未输出的运算符，这符合栈的 LIFO 语义，而不符合队列的 FIFO 语义。

</details>