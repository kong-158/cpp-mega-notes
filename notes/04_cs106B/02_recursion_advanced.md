# 02 Recursion Advanced：回溯、分支搜索与选择-探索-撤销

> 参考覆盖基线：CS106B recursion 后半段、subsets / permutations / maze / choose-explore-unchoose。  
> 本节定位：从“递归会展开”升级到“递归能搜索”。

---

## 模块一：正文讲解

### 1. 从单分支递归到搜索型递归

基础递归常把一个问题拆成一个更小问题，例如 `factorial(n)` 拆成 `factorial(n - 1)`。但在 CS106B 中，更重要的是另一类问题：当前这一步不止一个选择。比如一个元素可以选或不选，一个格子可以向四周走，一个位置可以放不同候选值。此时递归不再只是“求值”，而是在一棵决策树上做系统搜索。

和无组织暴力枚举相比，回溯的进步在于：它不是瞎试，而是把“所有可能”组织成一棵递归树，并允许我们在中途剪枝。算法思维的演化过程因此变成：暴力枚举 → 递归组织枚举 → 剪枝优化 → 若存在重叠子问题再进入 DP。

### 2. 回溯模板：choose → explore → unchoose

Stanford 风格非常强调这个模板：

1. 在当前状态做一个选择；
2. 递归探索该选择带来的后续状态；
3. 撤销这个选择，恢复现场；
4. 尝试下一个选择。

这套模板之所以重要，是因为它把“试错”变成可控过程。你不需要在脑中同时维护所有分支，只需保证每次进入下一层前状态正确，返回上一层后状态恢复即可。

### 3. 子集生成：最经典的二叉决策树

对于集合中的每个元素，都只有两种决定：选或不选。因此所有子集天然构成一棵二叉树。

```text
                {}
             /      \
         不选A       选A
         /   \       /  \
      不选B  选B  不选B  选B
```

```cpp
#include <iostream>
#include <string>
#include <vector>
using namespace std;

void generateSubsets(const vector<string>& items, int index, vector<string>& chosen) {
    // base case：所有元素都决定完毕
    if (index == static_cast<int>(items.size())) {
        cout << "{";
        for (int i = 0; i < static_cast<int>(chosen.size()); ++i) {
            cout << chosen[i];
            if (i + 1 < static_cast<int>(chosen.size())) cout << ", ";
        }
        cout << "}" << endl;
        return;
    }

    // 分支 1：不选当前元素
    generateSubsets(items, index + 1, chosen);

    // 分支 2：选择当前元素
    chosen.push_back(items[index]);
    generateSubsets(items, index + 1, chosen);
    chosen.pop_back();  // 撤销选择
}
```

#### 代码解析

- `index` 表示当前处理到哪个位置；
- `chosen` 保存当前路径上的选择结果；
- `push_back` / `pop_back` 成对出现，这是回溯代码最核心的状态恢复操作；
- 打印动作放在 base case，因为只有到叶子才得到一个完整解。

#### 与暴力法对比

最原始暴力可能会想着写很多层循环，但那只能处理固定规模。回溯的优势是：同一套递归结构适用于任意 `n`。

#### 易错点

- 忘记 `pop_back()`，后续分支状态被污染；
- 按值传递 `chosen` 虽然也能做，但会产生大量拷贝；
- `base case` 写错成 `index == size() - 1` 时容易漏状态。

### 4. 全排列：从“二选一”变成“从剩余元素中任选一个”

排列问题中，顺序有意义，所以每层不是“选 / 不选”，而是“从剩余候选中选一个放在当前位置”。

```text
start
├── A
│   ├── AB
│   │   └── ABC
│   └── AC
│       └── ACB
├── B ...
└── C ...
```

```cpp
#include <iostream>
#include <string>
#include <vector>
using namespace std;

void permute(vector<string>& items, int start) {
    if (start == static_cast<int>(items.size())) {
        for (const string& s : items) cout << s << " ";
        cout << endl;
        return;
    }

    for (int i = start; i < static_cast<int>(items.size()); ++i) {
        swap(items[start], items[i]);    // choose
        permute(items, start + 1);       // explore
        swap(items[start], items[i]);    // unchoose
    }
}
```

#### 代码解析

- 左边 `[0, start-1]` 视为已经固定好的前缀；
- `swap` 把某候选放到当前位；
- 递归结束后交换回来，保证兄弟分支看到的是同一个原始状态。

#### 易错点

- 忘记恢复交换；
- 有重复元素时会产生重复排列，需要额外去重；
- 把 `start == size() - 1` 与 `start == size()` 混淆。

### 5. 迷宫求路：回溯第一次与剪枝结合

迷宫问题特别适合体现回溯。思路是：若当前位置非法则失败；若到达终点则成功；否则标记当前位置，并尝试四个方向，只要一个方向成功即可。

```cpp
#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool solveMaze(vector<string>& maze, int r, int c) {
    int rows = static_cast<int>(maze.size());
    int cols = static_cast<int>(maze[0].size());

    if (r < 0 || r >= rows || c < 0 || c >= cols) return false;   // 越界
    if (maze[r][c] == '#' || maze[r][c] == '.') return false;     // 墙或已访问
    if (maze[r][c] == 'E') return true;                            // 终点

    char original = maze[r][c];
    maze[r][c] = '.';  // 标记访问

    if (solveMaze(maze, r - 1, c) ||
        solveMaze(maze, r + 1, c) ||
        solveMaze(maze, r, c - 1) ||
        solveMaze(maze, r, c + 1)) {
        return true;
    }

    maze[r][c] = original; // 回溯恢复
    return false;
}
```

#### 代码解析

- `visited` 标记防止在环路中无限打转；
- 只要某个方向成功，就立刻返回；
- 恢复现场让算法能在失败后继续尝试其他路径。

#### 状态树示意

```text
S
├── 上：失败
├── 下：继续
│   ├── 左：失败
│   └── 右：成功 -> E
└── 其余分支无需再试
```

#### 易错点

- 没有标记已访问；
- 失败后不恢复现场，其他分支受污染；
- 把“找任意一条路径”和“找最短路径”混淆，最短路应优先考虑 BFS。

### 6. 剪枝：回溯不是无脑搜

回溯的关键价值在于剪枝。所谓剪枝，就是在搜索树还没长大之前，就尽早砍掉不可能成功的分支。例如：

- N 皇后中，当前位置若与前面皇后冲突，就无需继续放；
- 组合求和中，当前和已经超过目标，就无需继续；
- 单词搜索中，当前前缀已不在字典前缀集合中，也可提前停。

```cpp
#include <cmath>
#include <vector>
using namespace std;

bool isSafe(const vector<int>& queens, int row, int col) {
    for (int r = 0; r < row; ++r) {
        int c = queens[r];
        if (c == col || abs(c - col) == abs(r - row)) {
            return false;
        }
    }
    return true;
}

int countQueens(vector<int>& queens, int row, int n) {
    if (row == n) return 1;

    int count = 0;
    for (int col = 0; col < n; ++col) {
        if (isSafe(queens, row, col)) {
            queens[row] = col;
            count += countQueens(queens, row + 1, n);
            queens[row] = -1;
        }
    }
    return count;
}
```

#### 代码解析

`isSafe` 就是剪枝条件。它让大量非法局面在树的高层就被排除，而不是等到整盘棋放满才发现错误。

### 7. 回溯、分治、DP 的边界

三者都可能用递归，但用途不同：

- 分治：把问题拆成独立子问题再合并，如 merge sort；
- 回溯：枚举选择并撤销，寻找可行解或全部解；
- DP：对重叠子问题缓存，避免重复计算。

理解这点很重要，因为很多同学只看到“都在递归”，却没看到目标与结构完全不同。

### 8. 复杂度：回溯常常仍是指数级，但更有组织

子集问题有 `2^n` 个状态，排列问题有 `n!` 个状态。回溯并不自动把指数问题变成多项式问题，它的价值在于：

1. 系统枚举所有可能；
2. 能在过程中加入剪枝；
3. 为后续 DP、图搜索建立统一搜索视角。

---

## 模块二：深度拓展

### 1. Stanford 专属：把回溯看成约束搜索

Stanford 很喜欢把 backtracking 放在“constraint solving”框架里理解：当前状态下有哪些合法选择？哪些约束能立即否掉一个分支？这比只背模板更深一层。

### 2. 经典面试题映射

本节可直接映射到 `Subsets`、`Permutations`、`Combination Sum`、`Generate Parentheses`、`Word Search`、`N-Queens` 等高频题。真正通用的问题不是“这题像哪道题”，而是“状态、选择、约束、撤销分别是什么”。

### 3. 工程中的体现

回溯在工程里常见于：配置搜索、组合优化、约束求解、小游戏 AI、小规模路由尝试等场景。它虽然常被刷题化，但本质上是通用搜索框架。

---

## 模块三：课程融合注记

### 1. 与 SJTU 数据结构的关系

回溯离不开状态存储：路径常用 `vector`，访问标记常用二维数组 / `set` / `vector<bool>`，剪枝可能依赖哈希表或字典树。也就是说，CS106B 的 backtracking 是建立在 SJTU 数据结构工具箱之上的。

### 2. 用 CS106L 改写 CS106B 代码

现代 C++ 中，回溯代码可以更清晰：用 `const vector<T>&` 传只读输入；用 lambda 写局部 DFS；用 `pair<int,int>` 和 structured bindings 表示坐标；用 `optional` 表示“可能找到解”。

### 3. 与 SJTU 程设基础语法结合

回溯题最考验基础语法：参数是否传引用，`push_back/pop_back` 是否成对，数组越界判断是否正确，`return` 位置是否清晰。算法思维再强，基础语法不稳也会失手。

---

## 模块四：检测题目

### 1. 概念辨析题

什么是 backtracking？它与普通单分支递归最核心的区别是什么？

<details><summary>参考答案</summary>

Backtracking 是一种在决策树上系统枚举选择、递归探索结果、再撤销现场尝试其他选择的搜索方法。与普通单分支递归相比，它通常每层有多个候选分支，并且显式维护“恢复现场”。

</details>

### 2. 手写代码题

写一个函数框架 `void printBinaryStrings(int n, string soFar)`，输出所有长度为 `n` 的二进制串。

<details><summary>参考答案</summary>

```cpp
void printBinaryStrings(int n, string soFar) {
    if (n == 0) {
        cout << soFar << endl;
        return;
    }
    printBinaryStrings(n - 1, soFar + '0');
    printBinaryStrings(n - 1, soFar + '1');
}
```

</details>

### 3. 复杂度分析题

生成长度为 `n` 集合的所有子集，为什么时间复杂度至少是 `Ω(2^n)`？

<details><summary>参考答案</summary>

因为一个含 `n` 个元素的集合共有 `2^n` 个不同子集。若题目要求输出所有子集，那么仅遍历这些结果本身就至少需要 `2^n` 级别的时间，因此不可能优于这个数量级。

</details>

### 4. 输出预测题

下面代码输出什么？

```cpp
void f(string s, int idx) {
    if (idx == (int)s.size()) {
        cout << s << endl;
        return;
    }
    f(s, idx + 1);
    s[idx] = '*';
    f(s, idx + 1);
}
```

<details><summary>参考答案</summary>

对输入 `"ab"`，输出：

```text
ab
a*
*b
**
```

</details>

### 5. 综合应用题

为什么 N 皇后中的合法性检查属于剪枝？

<details><summary>参考答案</summary>

因为一旦当前皇后放置后已经与前面的皇后冲突，就能立即判定这条分支不可能得到合法完整解，因此无需继续向下搜索。这是在中途提前砍掉无效分支，而不是最后统一验证。

</details>

### 6. 易错陷阱题

判断正误：回溯一定比暴力法快，因为它用了递归和剪枝。

<details><summary>参考答案</summary>

错误。回溯本质上仍可能是指数级搜索。它的优势是结构化枚举，并且有机会利用剪枝减少搜索空间；若剪枝效果差，仍可能非常慢。

</details>

### 7. 易错陷阱题

为什么 `chosen.push_back(x); ... chosen.pop_back();` 往往必须成对出现？

<details><summary>参考答案</summary>

因为 `push_back(x)` 表示当前分支做出选择，而递归返回后必须 `pop_back()` 恢复进入该分支前的状态，否则兄弟分支会在错误状态上继续搜索，导致结果污染。

</details>
