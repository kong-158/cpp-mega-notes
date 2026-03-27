# 04 Trees & BST：树、二叉树、遍历与二叉搜索树

> 对应教材主线：树的基本概念、二叉树性质、遍历、存储结构，以及 binary search tree 的查找插入删除。  
> 本节目标：从“层次关系”理解树结构，掌握二叉树递归定义与遍历规则，并能独立分析 BST 的效率与退化现象。

---

## 模块一：正文讲解

线性结构擅长描述“一前一后”的关系，但现实问题里大量对象并不是线性排成一列，而是存在层次与分支。例如文件系统、表达式、组织架构、比赛淘汰图，都天然适合用 **tree** 描述。教材强调：树结构的关键不是“长得像树”，而是它表现了一种 **one-to-many** 的层次关系。

### 1. 树的基本定义

树是由结点（node）组成的有限集合。若非空，则有且仅有一个根结点（root），其余结点可分成若干互不相交的子树。常见术语包括：

- parent / child：父子关系  
- sibling：兄弟结点  
- degree：结点的孩子个数  
- leaf：叶子结点，没有孩子的结点  
- depth / level / height：深度、层次、高度  

#### ASCII 图示：一般树

```text
            A
         /  |  \
        B   C   D
       / \      |
      E   F     G
```

在这棵树中，`A` 是 root，`E/F/G` 是 leaf。`A` 的 degree 为 3，整棵树的高度取决于最长根到叶路径。

### 2. 二叉树：每个结点最多两个孩子

二叉树（binary tree）是数据结构课程中的核心。它并不是“度为 2 的树”，而是“每个结点至多有两个孩子，并且区分 left child 与 right child”。左右次序很重要，因此左子树和右子树交换后通常视为不同二叉树。

#### ASCII 图示：二叉树

```text
        A
      /   \
     B     C
    / \     \
   D   E     F
```

### 3. 二叉树的递归定义

教材特别重视：二叉树天然适合递归描述。  
一棵二叉树要么为空树，要么由根结点、左子树、右子树构成。这个定义既是数学定义，也是代码实现基础。

```cpp
#include <iostream>
using namespace std;

struct TreeNode {
    int data;               // 当前结点数据
    TreeNode* left;         // 左孩子
    TreeNode* right;        // 右孩子

    TreeNode(int value) : data(value), left(nullptr), right(nullptr) {}
};
```

#### 代码解析

一个结点保存数据与两个指针。由于每棵子树本身还是二叉树，所以 `left` 和 `right` 指向的仍是 `TreeNode`。这就是“递归定义直接变成递归结构”。

### 4. 二叉树的重要性质

完全二叉树与满二叉树是教材高频考点。

- **满二叉树**：每一层都满。若高度为 `h`（根为第 1 层），总结点数为 `2^h - 1`。  
- **完全二叉树**：除最后一层外都满，最后一层从左到右连续排列。heap 就是完全二叉树。  

常见性质：

1. 第 `i` 层最多有 `2^(i-1)` 个结点。  
2. 高度为 `h` 的二叉树最多有 `2^h - 1` 个结点。  
3. 对任意二叉树，若叶子数为 `n0`，度为 2 的结点数为 `n2`，则 `n0 = n2 + 1`。  

这些性质常直接作为选择题、填空题、证明题出现。

### 5. 二叉树遍历：前序、中序、后序、层序

遍历是树章节的核心。递归遍历规则如下：

- preorder：根 -> 左 -> 右  
- inorder：左 -> 根 -> 右  
- postorder：左 -> 右 -> 根  
- level-order：按层从上到下、从左到右  

```cpp
#include <iostream>
using namespace std;

struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int value) : data(value), left(nullptr), right(nullptr) {}
};

void preorder(TreeNode* root) {
    if (root == nullptr) {
        return;                        // 空树直接返回
    }
    cout << root->data << " ";        // 先访问根
    preorder(root->left);              // 再遍历左子树
    preorder(root->right);             // 最后遍历右子树
}

void inorder(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left);
    cout << root->data << " ";        // 根在中间访问
    inorder(root->right);
}

void postorder(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";        // 根最后访问
}
```

#### 代码解析

三种深度优先遍历的差别只在“访问根结点”这一句放在什么位置。教材很喜欢用同一棵树让你手写三种遍历结果，因此必须真正理解顺序，而不是死背口诀。

#### ASCII 图示：遍历顺序示例

对下图：

```text
        4
      /   \
     2     6
    / \   / \
   1   3 5   7
```

- preorder：`4 2 1 3 6 5 7`  
- inorder：`1 2 3 4 5 6 7`  
- postorder：`1 3 2 5 7 6 4`  

### 6. 层序遍历：队列的应用

层序遍历要按层一层一层访问结点，因此通常借助 queue。

```cpp
#include <iostream>
#include <queue>
using namespace std;

void levelOrder(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        TreeNode* cur = q.front();
        q.pop();
        cout << cur->data << " ";

        if (cur->left != nullptr) {
            q.push(cur->left);
        }
        if (cur->right != nullptr) {
            q.push(cur->right);
        }
    }
}
```

#### 代码解析

队列保证先进入的上一层结点先被取出，因此可以自然实现“从上到下、从左到右”的访问顺序。这也直接连接了上一章 queue 的应用。

### 7. 二叉树的顺序存储与链式存储

完全二叉树非常适合顺序存储。若根结点下标为 1，则：

- 左孩子下标 `2i`  
- 右孩子下标 `2i+1`  
- 双亲下标 `i/2`  

#### ASCII 图示：完全二叉树与数组映射

```text
        1
      /   \
     2     3
    / \   /
   4   5 6

数组下标：1 2 3 4 5 6
数组内容：1 2 3 4 5 6
```

但对一般二叉树，尤其稀疏树，用数组会浪费大量空间，因此常用链式存储。

### 8. Binary Search Tree：查找有序化的二叉树

BST（binary search tree）满足：

- 左子树所有关键字都小于根  
- 右子树所有关键字都大于根  
- 左右子树本身也都是 BST  

#### ASCII 图示：BST

```text
        50
      /    \
    30      70
   /  \    /  \
 20   40  60   80
```

BST 的优势在于：查找时每次根据大小关系只进入一边子树，平均情况下像 binary search 一样不断缩小问题规模。

### 9. BST 查找

```cpp
#include <iostream>
using namespace std;

struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;
    BSTNode(int value) : key(value), left(nullptr), right(nullptr) {}
};

BSTNode* search(BSTNode* root, int target) {
    if (root == nullptr || root->key == target) {
        return root;
    }

    if (target < root->key) {
        return search(root->left, target);
    } else {
        return search(root->right, target);
    }
}
```

#### 代码解析

若 `target < root->key`，就不可能在右子树中，因此只递归左边；反之只递归右边。平均高度接近 `log n` 时，查找效率为 `O(log n)`；但若树退化成链，最坏为 `O(n)`。

### 10. BST 插入

```cpp
BSTNode* insert(BSTNode* root, int value) {
    if (root == nullptr) {
        return new BSTNode(value);    // 插到空位置上
    }

    if (value < root->key) {
        root->left = insert(root->left, value);
    } else if (value > root->key) {
        root->right = insert(root->right, value);
    }
    return root;                      // 返回根，便于递归回连
}
```

#### 代码解析

BST 插入的本质就是先按查找路径走到空位置，再把新结点接上。考试时很容易漏掉“递归返回后重新赋给 `root->left/right`”。

### 11. BST 删除：最重要也最易错

删除分三种情况：

1. 待删结点是叶子：直接删  
2. 待删结点只有一个孩子：用其孩子顶替  
3. 待删结点有两个孩子：通常用右子树最小结点或左子树最大结点替换  

```cpp
BSTNode* findMin(BSTNode* root) {
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}

BSTNode* remove(BSTNode* root, int value) {
    if (root == nullptr) {
        return nullptr;
    }

    if (value < root->key) {
        root->left = remove(root->left, value);
    } else if (value > root->key) {
        root->right = remove(root->right, value);
    } else {
        // 找到待删除结点
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            return nullptr;
        } else if (root->left == nullptr) {
            BSTNode* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            BSTNode* temp = root->left;
            delete root;
            return temp;
        } else {
            BSTNode* succ = findMin(root->right);   // 找后继
            root->key = succ->key;                  // 用后继值覆盖
            root->right = remove(root->right, succ->key);
        }
    }
    return root;
}
```

#### ASCII 图示：删除双孩子结点

```text
删除前：
        50
      /    \
    30      70
           /  \
         60    80

删除 50，选右子树最小 60 替代：

删除后：
        60
      /    \
    30      70
              \
               80
```

#### 易错点

1. 两孩子删除时，只替换值却忘记删后继原结点。  
2. 删除后不返回新子树根，导致父结点连不上。  
3. 把 BST 性质与普通二叉树混淆。  

### 12. BST 的中序遍历性质

这是教材和考试中的经典结论：**BST 的中序遍历结果是递增序列。**  
原因很直接：中序是“左、根、右”，而 BST 恰好满足左小右大。

### 各操作时间复杂度总览表

| 结构 / 操作 | search | insert | delete | traverse |
|---|---:|---:|---:|---:|
| 一般二叉树 | `O(n)` | 视定义而定 | 视定义而定 | `O(n)` |
| BST（平均） | `O(log n)` | `O(log n)` | `O(log n)` | `O(n)` |
| BST（最坏退化） | `O(n)` | `O(n)` | `O(n)` | `O(n)` |

---

## 模块二：应试考点

### 1. 期末常见考法

1. 给定树形，写出前序 / 中序 / 后序 / 层序遍历结果。  
2. 利用前序与中序，或后序与中序重建二叉树。  
3. 判断完全二叉树、满二叉树的结点数与层数关系。  
4. 手写 BST 查找、插入、删除。  
5. 证明或说明 BST 中序遍历为何有序。  

### 2. 复杂度推导套路

- 树遍历访问每个结点恰好一次，因此是 `O(n)`。  
- BST 的操作复杂度取决于树高 `h`，一般写为 `O(h)`；若树较平衡，`h = O(log n)`；若退化成链，`h = O(n)`。  
- 递归遍历的空间复杂度是递归栈深度，平均与树高相关。  

### 3. 手写代码评分关键步骤

- 遍历函数必须有空树基例。  
- BST 插入删除都要注意“递归后重新接回左/右子树”。  
- 删除双孩子结点时，后继 / 前驱替代后仍需递归删除原位置结点。  

### 4. 易混淆概念对比

| 易混点 | 正确理解 |
|---|---|
| 树 vs 二叉树 | 二叉树是有序树，左右子树不能随意互换 |
| 完全二叉树 vs 满二叉树 | 满二叉树每层都满；完全二叉树最后一层可不满但必须左对齐 |
| 二叉排序树 vs 堆 | BST 满足左小右大；heap 满足父子优先级，不保证整棵树中序有序 |
| 中序有序的树 | 仅对 BST 成立，不是所有二叉树都成立 |

---

## 模块三：课程融合注记

- **与 SJTU 程序设计（C++）的关系**：树的实现依赖结构体、指针、递归函数，这正建立在前置语法课基础之上。  
- **与 CS106B 的关系**：递归树问题是 CS106B 核心，tree recursion、decision tree、backtracking 都在此基础上展开。很多题会让你从遍历进一步走到路径、子树信息汇总、分治递归。  
- **与 CS106L 的关系**：STL 中 `set` / `map` 通常基于 balanced search tree 实现。本节是理解“为什么 `set::find` 通常是 `O(log n)`”的理论根基。  
- **与后续平衡树、堆章节的关系**：BST 解决了“有序查找”问题，但可能退化；heap 则专注于优先级访问；balanced tree 则进一步保证高度稳定。  

STL 对应关系：

| 本章概念 | STL / 现代 C++ 对应 |
|---|---|
| BST 思想 | `std::set`, `std::map` 的查找树底层直觉 |
| 层序遍历 | `queue` 辅助 BFS |
| 深度优先遍历 | 递归 / `stack` 辅助 |

---

## 模块四：检测题目

### 1. 概念辨析题

二叉树是否等同于“每个结点度都恰好为 2 的树”？

<details><summary>参考答案</summary>

不等同。二叉树要求每个结点至多有两个孩子，并区分左孩子与右孩子；有些结点可以只有一个孩子甚至没有孩子。

</details>

### 2. 手写代码题

写一个递归函数 `int countNodes(TreeNode* root)`，返回二叉树结点总数。

<details><summary>参考答案</summary>

```cpp
int countNodes(TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + countNodes(root->left) + countNodes(root->right);
}
```

</details>

### 3. 复杂度分析题

分析递归前序遍历二叉树的时间复杂度与空间复杂度。

<details><summary>参考答案</summary>

每个结点访问一次，因此时间复杂度为 `O(n)`。空间复杂度由递归栈深度决定，为 `O(h)`，其中 `h` 是树高；最坏退化为链时可达 `O(n)`。

</details>

### 4. 输出预测题

对下图二叉树写出中序遍历结果：

```text
      8
     / \
    3   10
   / \    \
  1   6    14
```

<details><summary>参考答案</summary>

中序遍历为左、根、右，因此结果是：`1 3 6 8 10 14`。

</details>

### 5. 综合应用题

为什么 BST 的中序遍历结果一定是升序序列？

<details><summary>参考答案</summary>

因为 BST 满足左子树所有关键字小于根，右子树所有关键字大于根；中序遍历顺序恰好是“左子树、根、右子树”，所以访问顺序自然从小到大。

</details>

### 6. 易错陷阱题

判断：BST 的查找复杂度恒为 `O(log n)`。

<details><summary>参考答案</summary>

错误。BST 的查找复杂度取决于树高。若插入序列有序，树可能退化成链表，此时查找最坏为 `O(n)`；只有在较平衡时才接近 `O(log n)`。

</details>

### 7. 删除操作题

BST 中删除一个同时拥有左右孩子的结点，常见处理方法是什么？

<details><summary>参考答案</summary>

通常用其 inorder successor（右子树最小结点）或 inorder predecessor（左子树最大结点）替换该结点的关键字，再递归删除后继 / 前驱原来的结点。

</details>

### 8. 性质题

已知某二叉树有 8 个叶子结点，且所有非叶结点度都为 2，问度为 2 的结点个数是多少？

<details><summary>参考答案</summary>

根据二叉树性质 `n0 = n2 + 1`，所以 `n2 = n0 - 1 = 7`。

</details>