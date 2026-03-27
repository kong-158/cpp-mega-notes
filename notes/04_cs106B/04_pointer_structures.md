# 04 Pointer Structures：链式结构、树形结构与指针级算法思维

> 参考覆盖基线：CS106B linked structures / trees / heap foundations 中与 node-based structure 相关内容。  
> 本节定位：从“数组下标思维”过渡到“节点与连接关系思维”。

---

## 模块一：正文讲解

### 1. 为什么 pointer structures 是算法思维的重要分水岭

在 SJTU 程设或早期数据结构学习中，很多题都默认数据连续存储：数组、`vector`、字符串、二维表。此时算法主要围绕“下标、区间、位置”展开。但 CS106B 很快会让你面对另一类问题：数据不再天然连续，结构由节点和指针关系定义。此时你解决问题时首先关心的不再是“第几个元素”，而是“当前节点是谁、它连向哪里、局部修改会影响哪些结构关系”。

这一步非常关键，因为很多更高级结构——linked list、tree、graph、trie、heap 的某些实现——都要求你从“值”转向“连接关系”。暴力思路往往是先把结构转成数组再处理；真正的算法思维则是直接在结构上操作。

### 2. 单链表：最基础的 pointer structure

链表节点通常定义为：一个值 + 一个指向下一个节点的指针。

```cpp
#include <iostream>
using namespace std;

struct ListNode {
    int value;           // 当前节点存储的数据
    ListNode* next;      // 指向下一个节点，若为空则说明到表尾
};
```

与数组不同，链表的逻辑顺序由 `next` 决定，而不是地址连续性决定。因此遍历链表的标准模式是“顺着指针往后走”。

```cpp
void printList(ListNode* head) {
    ListNode* cur = head;
    while (cur != nullptr) {
        cout << cur->value << " ";
        cur = cur->next;
    }
    cout << endl;
}
```

#### 代码解析

- `head` 是整个链表的入口；
- `cur` 是工作指针，避免破坏原始头指针；
- 判空条件 `cur != nullptr` 是链表遍历的基本边界。

#### 易错点

- 直接移动 `head`，导致头指针丢失；
- 忘记判空就访问 `cur->value`；
- 把“链表长度”当成数组下标来用。

### 3. 插入与删除：链表的真正核心是指针重连

链表的优势不是随机访问，而是局部修改方便。插入和删除的本质都不是“搬元素”，而是“改指针”。

#### 头插

```cpp
void insertFront(ListNode*& head, int value) {
    ListNode* node = new ListNode{value, head};
    head = node;
}
```

#### 删除首个目标值

```cpp
bool removeFirst(ListNode*& head, int target) {
    if (head == nullptr) return false;

    if (head->value == target) {
        ListNode* trash = head;
        head = head->next;
        delete trash;
        return true;
    }

    ListNode* cur = head;
    while (cur->next != nullptr && cur->next->value != target) {
        cur = cur->next;
    }

    if (cur->next == nullptr) return false;

    ListNode* trash = cur->next;
    cur->next = cur->next->next;
    delete trash;
    return true;
}
```

#### 指针变化图示

```text
删除前： A -> B -> C -> D
             ^
            cur

删除 B 后：A ------> C -> D
```

#### 易错点

- 删除头节点时忘记单独处理；
- `delete` 后继续使用悬空指针；
- 写成 `cur = cur->next->next`，误移动工作指针而非重连链。

### 4. 链表递归：结构天然适合递归定义

链表之所以适合递归，是因为“一个链表 = 头节点 + 余下链表”。这与数学归纳式结构完全一致。

```cpp
int sumList(ListNode* head) {
    if (head == nullptr) {
        return 0;
    }
    return head->value + sumList(head->next);
}
```

#### 递归结构图

```text
[3] -> [5] -> [2] -> null
= 3 + sumList([5] -> [2])
= 3 + 5 + sumList([2])
= 3 + 5 + 2 + 0
```

这类问题很好地体现了 CS106B 的核心：不要被实现细节吓住，要先看清结构定义。

### 5. 树结构：从线性“next”到分叉“children”

树是 pointer structures 的进一步扩展。一个二叉树节点通常包含值、左子树指针、右子树指针。

```cpp
struct TreeNode {
    int value;
    TreeNode* left;
    TreeNode* right;
};
```

树的递归定义更自然：一棵树要么为空，要么由根节点和左右子树组成。因此很多树算法都可以直接照着定义写。

#### 计算树高

```cpp
#include <algorithm>

int treeHeight(TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + max(treeHeight(root->left), treeHeight(root->right));
}
```

#### 代码解析

- 空树高度为 0；
- 非空树高度 = 1 + 左右子树高度最大值；
- 每层只关心“当前根如何利用子树答案”。

#### 易错点

- 把空树高度写成 `-1` 也可以，但整份代码要统一定义；
- 忘记包含 `<algorithm>` 或使用 `std::max`；
- 将节点数与高度混淆。

### 6. 树遍历：前序、中序、后序本质是“处理根”的时机不同

```cpp
void preorder(TreeNode* root) {
    if (root == nullptr) return;
    cout << root->value << " ";
    preorder(root->left);
    preorder(root->right);
}

void inorder(TreeNode* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->value << " ";
    inorder(root->right);
}

void postorder(TreeNode* root) {
    if (root == nullptr) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->value << " ";
}
```

#### ASCII 图示

```text
      4
     / \
    2   6
   / \ / \
  1  3 5  7

preorder : 4 2 1 3 6 5 7
inorder  : 1 2 3 4 5 6 7
postorder: 1 3 2 5 7 6 4
```

#### 与暴力法对比

如果把树先摊平成数组再处理，就丢失了结构。递归遍历直接顺着结构走，既自然又高效。

### 7. Binary Search Tree：结构 + 有序约束

BST 在普通二叉树上增加约束：左子树所有值小于根，右子树所有值大于根。于是搜索可以不再遍历整棵树，而是像 binary search 一样利用结构排除一半。

```cpp
bool contains(TreeNode* root, int target) {
    if (root == nullptr) return false;
    if (root->value == target) return true;

    if (target < root->value) {
        return contains(root->left, target);
    } else {
        return contains(root->right, target);
    }
}
```

#### 思维进化

- 暴力树搜索：左右子树都搜；
- BST 搜索：根据有序性质只搜一边；
- 这正是“结构约束带来复杂度下降”的典型体现。

### 8. 内存管理：pointer structures 最大的工程风险

CS106B 常让学生手动 `new/delete`，这是为了让你真正理解对象生命周期与所有权。但从工程角度看，这也是最容易出错的地方：

- memory leak：申请了没释放；
- dangling pointer：释放后还访问；
- double delete：同一块内存重复释放；
- shallow copy：多个指针误共享同一资源。

因此，手写指针结构的算法训练非常重要；但写工程代码时，应逐步引入 RAII 与 smart pointers。

---

## 模块二：深度拓展

### 1. Stanford 专属：从 node-based thinking 到 recursive decomposition

Stanford 讲 pointer structures 时，重点不是“指针语法多难”，而是“节点结构天然递归”。list 是 head + rest，tree 是 root + subtrees，graph 是 node + neighbors。理解这一层后，很多题目会从恐惧变成模板化。

### 2. 经典面试题映射

本节可映射到 `Reverse Linked List`、`Merge Two Sorted Lists`、`Remove Nth Node From End`、`Maximum Depth of Binary Tree`、`Validate BST`、`Lowest Common Ancestor` 等高频题。

### 3. 工程中的体现

浏览器 DOM、文件目录、AST、网络拓扑、缓存淘汰链表、任务依赖树等都属于 pointer-structured data。工程里不一定显式写裸指针，但结构思想完全一致。

---

## 模块三：课程融合注记

### 1. 与 SJTU 数据结构的关系

SJTU 数据结构教你链表、树、二叉排序树的定义与基本操作；CS106B 进一步强调：这些不是静态知识点，而是算法在结构上的展开平台。数据结构是“地形”，算法是“走法”。

### 2. 用 CS106L 现代 C++ 改写

现代 C++ 中，树节点可用 `std::unique_ptr<TreeNode>` 管理所有权；遍历函数可接收原始观察指针或引用；容器型辅助逻辑可交给 `vector` / `queue` / `stack`。这能显著减少手动 `delete` 风险。

### 3. 与 SJTU 程设基础语法结合

本章强依赖指针、引用、结构体、函数参数传递、作用域和生命周期知识。尤其 `ListNode*& head` 这种“引用传递指针”的写法，是基础语法与结构算法交叉的高频考点。

---

## 模块四：检测题目

### 1. 概念辨析题

为什么说链表删除节点的本质是“改连接”，而不是“删值”？

<details><summary>参考答案</summary>

因为链表的顺序由指针关系决定。删除节点时，真正关键是让前驱节点跳过当前节点，重新连到后继节点；值本身只是节点中的数据，修改值并不能改变结构关系。

</details>

### 2. 手写代码题

写出一个递归函数 `int countNodes(TreeNode* root)`，统计二叉树节点总数。

<details><summary>参考答案</summary>

```cpp
int countNodes(TreeNode* root) {
    if (root == nullptr) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}
```

</details>

### 3. 复杂度分析题

分析递归求链表长度函数 `length(head) = 1 + length(head->next)` 的时间和空间复杂度，并写出推导过程。

<details><summary>参考答案</summary>

若链表长度为 `n`，递推式为 `T(n)=T(n-1)+O(1)`，展开得 `T(n)=O(n)`。同时递归深度也是 `n`，因此额外栈空间为 `O(n)`。

</details>

### 4. 输出预测题

若二叉树为根 2，左子树 1，右子树 3，则执行 `inorder(root)` 输出什么？

<details><summary>参考答案</summary>

输出为 `1 2 3`。因为中序遍历顺序是 left → root → right。

</details>

### 5. 综合应用题

为什么在 BST 中搜索目标值通常比在普通二叉树中搜索更高效？

<details><summary>参考答案</summary>

因为 BST 具有左小右大的有序约束，比较根节点后就能排除一整棵子树；普通二叉树没有这种信息，通常需要同时搜索左右两边。

</details>

### 6. 易错陷阱题

判断正误：只要 `delete p;` 执行了，`p` 就自动变成 `nullptr`。

<details><summary>参考答案</summary>

错误。`delete p;` 只释放 `p` 指向的内存，不会自动把变量 `p` 置空。此时 `p` 成为 dangling pointer，若继续访问会产生未定义行为。

</details>

### 7. 易错陷阱题

为什么修改链表头节点时往往需要 `ListNode*& head` 或返回新头指针？

<details><summary>参考答案</summary>

因为头指针本身可能变化，例如头插、删除首节点等操作都会让链表入口改变。若只按值传递 `ListNode* head`，函数内修改不会反映到调用者。

</details>
