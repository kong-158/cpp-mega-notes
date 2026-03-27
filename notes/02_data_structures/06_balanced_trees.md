# 06 Balanced Trees：平衡二叉搜索树、AVL 与查找稳定性

> 对应教材主线：二叉搜索树退化问题、平衡思想、AVL tree 的平衡条件与旋转调整。  
> 本节目标：理解“为什么需要平衡树”，掌握失衡类型与四种旋转，并能分析平衡树相对 BST 的优势。

---

## 模块一：正文讲解

普通 BST 的核心优点是“平均情况下查找快”，但它有一个致命弱点：插入序列稍不理想，就可能退化成单链表。比如依次插入 `10, 20, 30, 40, 50`，会得到一棵完全偏斜的树，此时查找、插入、删除都退化为 `O(n)`。教材在这里引入 **balanced tree**，就是为了让查找树的高度始终保持在 `O(log n)` 级别。

### 1. 为什么 BST 会退化

#### ASCII 图示：有序插入导致退化

```text
插入 10, 20, 30, 40, 50 后：

10
  \
   20
     \
      30
        \
         40
           \
            50
```

这棵树虽然形式上仍是 BST，但高度接近 `n`，已经失去“折半查找”效果。

### 2. AVL 树的平衡条件

教材中最经典的平衡树是 **AVL tree**。它要求：对树中每个结点，左子树与右子树的高度差绝对值不超过 1。

定义平衡因子：

`balance factor = height(left) - height(right)`

若平衡因子只能取 `-1, 0, 1`，则该结点平衡。整棵树所有结点都平衡时，就是 AVL 树。

#### ASCII 图示：平衡 vs 失衡

```text
平衡：                失衡：
    30                   30
   /  \                 /
 20   40               20
                         /
                        10

左高右高差 <= 1        左高右低差 = 2
```

### 3. 旋转的本质

AVL 调整不是“重新排序所有结点”，而是在局部做结构变换，让高度恢复平衡，同时保持 BST 的中序序列不变。旋转分为四类：

1. LL（右旋）  
2. RR（左旋）  
3. LR（先左后右）  
4. RL（先右后左）  

### 4. LL 型失衡与右旋

当某结点左子树过高，且失衡点的左孩子也是“左高”，即发生 LL。

#### ASCII 图示：LL 右旋

```text
失衡前：
        30
       /
     20
    /
  10

对 30 右旋后：
      20
     /  \
   10   30
```

```cpp
struct AVLNode {
    int key;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(int value) : key(value), left(nullptr), right(nullptr), height(1) {}
};

int getHeight(AVLNode* node) {
    return node == nullptr ? 0 : node->height;
}

void updateHeight(AVLNode* node) {
    if (node != nullptr) {
        int lh = getHeight(node->left);
        int rh = getHeight(node->right);
        node->height = (lh > rh ? lh : rh) + 1;
    }
}

AVLNode* rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);
    updateHeight(x);
    return x;
}
```

#### 代码解析

右旋后，原来的左孩子 `x` 上升为子树根，原根 `y` 变成 `x` 的右孩子，中间子树 `T2` 接回 `y` 的左边。注意：旋转不改变中序序列，因此 BST 性质得以保留。

### 5. RR 型失衡与左旋

RR 是 LL 的镜像情况：右子树过高，且右孩子也是“右高”。

#### ASCII 图示：RR 左旋

```text
失衡前：
  10
    \
     20
       \
        30

左旋后：
      20
     /  \
   10   30
```

```cpp
AVLNode* rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);
    return y;
}
```

### 6. LR 与 RL：双旋转

#### LR 型

失衡点左高，但其左孩子右高。做法：先对左孩子左旋，再对失衡点右旋。

```text
失衡前：
      30
     /
   10
     \
      20

先对 10 左旋：
      30
     /
   20
  /
10

再对 30 右旋：
      20
     /  \
   10   30
```

#### RL 型

失衡点右高，但其右孩子左高。做法：先对右孩子右旋，再对失衡点左旋。

```cpp
AVLNode* rebalance(AVLNode* node) {
    updateHeight(node);
    int balance = getHeight(node->left) - getHeight(node->right);

    if (balance > 1) {
        if (getHeight(node->left->left) >= getHeight(node->left->right)) {
            return rotateRight(node);                 // LL
        } else {
            node->left = rotateLeft(node->left);      // LR 第一步
            return rotateRight(node);                 // LR 第二步
        }
    }

    if (balance < -1) {
        if (getHeight(node->right->right) >= getHeight(node->right->left)) {
            return rotateLeft(node);                  // RR
        } else {
            node->right = rotateRight(node->right);   // RL 第一步
            return rotateLeft(node);                  // RL 第二步
        }
    }

    return node;
}
```

### 7. AVL 插入

AVL 插入的逻辑是：先按 BST 规则插入，再沿递归返回路径更新高度并检查失衡，一旦失衡就旋转调整。

```cpp
AVLNode* insert(AVLNode* root, int key) {
    if (root == nullptr) {
        return new AVLNode(key);
    }

    if (key < root->key) {
        root->left = insert(root->left, key);
    } else if (key > root->key) {
        root->right = insert(root->right, key);
    } else {
        return root;  // 不插入重复值
    }

    return rebalance(root);
}
```

#### 代码解析

与普通 BST 相比，关键新增步骤是：

1. 维护 `height`  
2. 计算平衡因子  
3. 判断属于哪种失衡并旋转  

### 8. AVL 删除

删除本质上仍是 BST 删除，再沿返回路径更新高度和重平衡。相比插入，删除后可能一路向上多个结点都失衡，因此实现更复杂。考试中常把删除逻辑拆成“先用 BST 删除，再说明如何平衡”来考，不一定要求你完整写出长代码，但一定要求理解过程。

### 9. 平衡树的优势与代价

AVL 相比普通 BST：

- 优势：高度稳定，查找性能更有保证  
- 代价：每次插入 / 删除都要维护高度并可能旋转，实现复杂度更高  

这就是数据结构设计中的经典 trade-off：**为了稳定的查询效率，付出额外维护成本。**

### 各操作时间复杂度总览表

| 结构 / 操作 | search | insert | delete | extra maintenance |
|---|---:|---:|---:|---:|
| 普通 BST（平均） | `O(log n)` | `O(log n)` | `O(log n)` | 无 |
| 普通 BST（最坏） | `O(n)` | `O(n)` | `O(n)` | 无 |
| AVL | `O(log n)` | `O(log n)` | `O(log n)` | 需更新高度与旋转 |

---

## 模块二：应试考点

### 1. 期末常见考法

1. 说明 BST 为什么会退化。  
2. 给出插入序列，画出 AVL 调整过程。  
3. 判断某次插入导致的是 LL / RR / LR / RL 哪一类失衡。  
4. 手写单旋或双旋后的结构。  
5. 比较普通 BST 与 AVL 的查找复杂度稳定性。  

### 2. 复杂度推导套路

- AVL 的操作复杂度核心仍是树高 `h`。由于 AVL 保证高度为 `O(log n)`，所以查找、插入、删除都能保持 `O(log n)`。  
- 旋转本身只改动常数个指针，是 `O(1)`；真正的总代价在沿路径回溯更新高度，为 `O(log n)`。  

### 3. 手写代码评分关键步骤

- 必须能判断失衡类型。  
- 单旋和双旋的顺序不能写反。  
- 旋转后别忘了更新高度。  
- 递归返回的新根必须重新接回父结点。  

### 4. 易混淆概念对比

| 易混点 | 正确理解 |
|---|---|
| 平衡二叉树 vs 完全二叉树 | 平衡关注左右高度差；完全关注层次填充形态 |
| AVL vs BST | AVL 是带平衡约束的 BST |
| LL / RR vs LR / RL | 前两者单旋，后两者双旋 |
| 旋转会破坏 BST 吗？ | 不会，合法旋转保持中序序列不变 |

---

## 模块三：课程融合注记

- **与 SJTU 程序设计（C++）的关系**：AVL 实现需要函数封装、递归、结构体指针与较强的代码组织能力，是基础语法的综合应用。  
- **与 CS106B 的关系**：balanced tree 体现了“维护不变量（invariant）”的算法思想，这是更高级数据结构与算法设计的共通主题。  
- **与 CS106L 的关系**：STL 的 `set` / `map` 通常不是 AVL 而是 red-black tree，但两者都属于 balanced BST。理解 AVL 后，很容易接受 STL 有序关联容器为何能稳定 `O(log n)`。  
- **与 SJTU 程设基础的支撑关系**：若对递归返回值、指针重连、类封装不熟，AVL 代码很难写对，因此它也是检验 C++ 基础是否扎实的经典章节。  

STL 对应关系：

| 本章结构 | STL 直觉映射 |
|---|---|
| Balanced BST | `std::set`, `std::map`, `std::multiset`, `std::multimap` |
| 旋转维护平衡 | STL 内部实现细节的思想来源 |

---

## 模块四：检测题目

### 1. 概念辨析题

AVL 树和普通 BST 的关系是什么？

<details><summary>参考答案</summary>

AVL 树是带有严格平衡条件的二叉搜索树。它既满足 BST 的左小右大性质，又要求每个结点左右子树高度差不超过 1。

</details>

### 2. 手写代码题

写出 AVL 结点高度更新函数 `updateHeight`。

<details><summary>参考答案</summary>

```cpp
void updateHeight(AVLNode* node) {
    if (node != nullptr) {
        int lh = getHeight(node->left);
        int rh = getHeight(node->right);
        node->height = (lh > rh ? lh : rh) + 1;
    }
}
```

</details>

### 3. 复杂度分析题

说明 AVL 树查找复杂度为什么是 `O(log n)`。

<details><summary>参考答案</summary>

AVL 树始终维持平衡，其高度保持在 `O(log n)`。查找沿根到某结点的一条路径进行，访问结点数不超过树高，因此时间复杂度为 `O(log n)`。

</details>

### 4. 输出预测题

依次向空 AVL 树插入 `30, 20, 10`，最终根结点是什么？

<details><summary>参考答案</summary>

插入后出现 LL 型失衡，对 30 做右旋，最终根结点为 `20`。

</details>

### 5. 综合应用题

解释 LR 型失衡为什么不能只做一次右旋。

<details><summary>参考答案</summary>

因为 LR 型中，失衡点的左子树本身是“右高”，若直接右旋不能恢复正确平衡，且结构仍不理想。必须先对左孩子做左旋，把它变成 LL 型，再对失衡点做右旋。

</details>

### 6. 易错陷阱题

判断：AVL 树既然是平衡的，就一定是完全二叉树。

<details><summary>参考答案</summary>

错误。平衡二叉树只要求各结点左右子树高度差不超过 1，不要求结点按层连续填满；完全二叉树是另一种结构形态要求。

</details>

### 7. 旋转识别题

若某结点平衡因子为 `-2`，且其右孩子的平衡因子为 `+1`，应进行哪种调整？

<details><summary>参考答案</summary>

这是 RL 型失衡，应先对右孩子右旋，再对当前失衡结点左旋。

</details>

### 8. 对比题

在查找操作极其频繁、更新也不少的场景中，为什么常比普通 BST 更倾向于 balanced BST？

<details><summary>参考答案</summary>

因为普通 BST 最坏可能退化成链表，查找性能不稳定；balanced BST 虽然插入删除时要额外维护平衡，但能更稳定地保证 `O(log n)` 查找，是更可靠的折中方案。

</details>