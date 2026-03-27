# 06 Dynamic Programming：从重复搜索到状态复用

> 参考覆盖基线：CS106B 中与 recursion optimization、memoization、optimization problems、grid/path/counting 相关的动态规划思想。  
> 本节定位：把“会搜索”进一步升级为“会识别重复子问题并缓存”。

---

## 模块一：正文讲解

### 1. 为什么 DP 是对递归搜索的又一次进化

很多同学第一次接触 dynamic programming 时，会把它理解成“背表格”或“套模板”。但从 CS106B 的脉络看，DP 其实是递归搜索自然演化出来的结果。前面我们已经学会：遇到问题可以递归分解，必要时还可以回溯枚举所有选择。可一旦搜索树中出现大量重复子问题，朴素递归就会做无数次重复劳动。DP 的核心价值，就在于把这些重复结果缓存起来，不再重算。

因此算法思维的演化过程可以写成：

- 暴力枚举：把所有可能都试一遍；
- 递归分解：把问题写成更小子问题；
- 回溯搜索：系统枚举多分支选择；
- 动态规划：发现重叠子问题并复用结果。

DP 并不是和 recursion 对立，而是“带记忆的 recursion”或者“把 recursion 改写成迭代表”。

### 2. 判断一个问题适不适合 DP：两个关键词

一个问题适合 dynamic programming，通常要满足两个条件：

1. **Optimal substructure**：大问题的最优解能由子问题最优解推出；
2. **Overlapping subproblems**：递归过程中会反复遇到相同子问题。

如果只有第一个条件而没有第二个条件，分治往往就够了；如果两个条件都明显存在，DP 往往就值得考虑。

### 3. Fibonacci：最经典的“重复子问题”示范

先看最朴素的递归：

```cpp
#include <iostream>
using namespace std;

long long fib(int n) {
    if (n <= 1) {
        return n;
    }
    return fib(n - 1) + fib(n - 2);
}
```

它很符合数学定义，但效率极差，因为 `fib(n - 2)` 在 `fib(n - 1)` 内部已经被算过很多次。

#### 递归树示意

```text
fib(5)
├── fib(4)
│   ├── fib(3)
│   │   ├── fib(2)
│   │   └── fib(1)
│   └── fib(2)
└── fib(3)
    ├── fib(2)
    └── fib(1)
```

从图上就能看出：`fib(3)`、`fib(2)` 被反复计算。

### 4. Memoization：自顶向下缓存递归结果

如果一个状态已经算过，就直接返回缓存值。这样递归结构仍然保留，但重复计算被消除。

```cpp
#include <iostream>
#include <vector>
using namespace std;

long long fibMemo(int n, vector<long long>& memo) {
    if (n <= 1) {
        return n;
    }

    if (memo[n] != -1) {
        return memo[n];
    }

    memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
    return memo[n];
}
```

#### 代码解析

- `memo[n]` 表示“状态 `n` 的答案”；
- 若缓存不为 `-1`，说明已算过；
- 每个状态最多计算一次，因此时间复杂度从指数级降到线性级。

#### 易错点

- 忘记初始化 `memo`；
- 用 `-1` 作为未计算标记时，要确保答案本身不可能是 `-1`；
- 把“参数不同但本质状态相同”的情况拆成多个重复状态。

### 5. Bottom-up：把递归关系改写成状态转移表

同一个问题也可以用迭代写法。从最小状态开始，逐步推出更大状态。

```cpp
long long fibDP(int n) {
    if (n <= 1) return n;

    vector<long long> dp(n + 1, 0);
    dp[0] = 0;
    dp[1] = 1;

    for (int i = 2; i <= n; ++i) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }
    return dp[n];
}
```

#### 状态转移图

```text
dp[0] = 0
dp[1] = 1
dp[2] = dp[1] + dp[0]
dp[3] = dp[2] + dp[1]
...
dp[n] = dp[n-1] + dp[n-2]
```

#### 与暴力法对比

暴力递归只知道“继续往下拆”；DP 知道“这个小问题我以前已经解过，不要再算”。

### 6. 爬楼梯 / counting paths：DP 的计数型原型

假设一次可以爬 1 阶或 2 阶，问爬到第 `n` 阶有多少种方法。朴素想法是：最后一步不是从 `n-1` 来，就是从 `n-2` 来。所以有：

`ways(n) = ways(n - 1) + ways(n - 2)`

```cpp
int climbStairs(int n) {
    if (n <= 1) return 1;

    vector<int> dp(n + 1, 0);
    dp[0] = 1;
    dp[1] = 1;

    for (int i = 2; i <= n; ++i) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }
    return dp[n];
}
```

这类问题能帮助你形成一个非常重要的 DP 视角：不要从“整条路径怎么走”出发，而要从“最后一步来自哪里”出发。

### 7. Grid DP：路径、最小代价与二维状态

网格题是 CS106B 和面试中都非常常见的一类。比如：从左上角走到右下角，只能向右或向下，问共有多少种走法。

```cpp
#include <vector>
using namespace std;

int countPaths(int rows, int cols) {
    vector<vector<int>> dp(rows, vector<int>(cols, 0));

    for (int r = 0; r < rows; ++r) {
        dp[r][0] = 1;
    }
    for (int c = 0; c < cols; ++c) {
        dp[0][c] = 1;
    }

    for (int r = 1; r < rows; ++r) {
        for (int c = 1; c < cols; ++c) {
            dp[r][c] = dp[r - 1][c] + dp[r][c - 1];
        }
    }
    return dp[rows - 1][cols - 1];
}
```

#### 状态转移图示

```text
dp[r][c]
   ↑
dp[r-1][c]

dp[r][c-1] -> dp[r][c]
```

#### 代码解析

- `dp[r][c]` 表示走到格子 `(r, c)` 的方案数；
- 当前格子的方案数来自上方和左方；
- 边界第一行、第一列通常要单独初始化。

#### 易错点

- 忘记初始化边界；
- 行列索引混淆；
- 状态定义不清，导致转移式也混乱。

### 8. Optimization DP：不是数方案，而是求最优

DP 也常用于最值问题。例如最小路径和：从左上角走到右下角，每个格子有代价，问总代价最小是多少。

```cpp
int minPathSum(const vector<vector<int>>& grid) {
    int rows = static_cast<int>(grid.size());
    int cols = static_cast<int>(grid[0].size());

    vector<vector<int>> dp(rows, vector<int>(cols, 0));
    dp[0][0] = grid[0][0];

    for (int r = 1; r < rows; ++r) {
        dp[r][0] = dp[r - 1][0] + grid[r][0];
    }
    for (int c = 1; c < cols; ++c) {
        dp[0][c] = dp[0][c - 1] + grid[0][c];
    }

    for (int r = 1; r < rows; ++r) {
        for (int c = 1; c < cols; ++c) {
            dp[r][c] = min(dp[r - 1][c], dp[r][c - 1]) + grid[r][c];
        }
    }
    return dp[rows - 1][cols - 1];
}
```

#### 思维变化

- 暴力：枚举所有路径，算出最小值；
- DP：每个位置只关心“到这里的最优代价是多少”；
- 一旦子问题最优值可复用，整体问题就能高效求解。

### 9. 经典一维 DP：Longest Increasing Subsequence 的入门视角

虽然 LIS 有更优的 `O(n log n)` 解法，但用 `O(n^2)` DP 很适合建立状态意识。

定义 `dp[i]` 为“以 `nums[i]` 结尾的最长递增子序列长度”。那么：

`dp[i] = 1 + max(dp[j])`，其中 `j < i` 且 `nums[j] < nums[i]`

```cpp
int lengthOfLIS(const vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    vector<int> dp(n, 1);
    int ans = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < i; ++j) {
            if (nums[j] < nums[i]) {
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
        ans = max(ans, dp[i]);
    }
    return ans;
}
```

#### 易错点

- 把“子序列”误写成“子串 / 连续子数组”；
- 状态定义成“前 i 个元素的答案”还是“以 i 结尾的答案”没有分清；
- 转移时遗漏合法前驱条件。

### 10. 空间优化：不是所有 DP 都要整张表

若当前状态只依赖前几个状态，就不必保存整张 `dp` 表。例如 Fibonacci 只需前两项：

```cpp
long long fibOptimized(int n) {
    if (n <= 1) return n;

    long long prev2 = 0;
    long long prev1 = 1;
    for (int i = 2; i <= n; ++i) {
        long long cur = prev1 + prev2;
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}
```

这说明 DP 不只是“开数组”，而是对依赖关系的精确把握。

---

## 模块二：深度拓展

### 1. Stanford 专属：把 recursion tree 压缩成 state graph

从 Stanford 的视角看，DP 可以理解为：原本巨大的 recursion tree 中，很多节点其实代表同一个状态。memoization 的作用，就是把这棵树压缩成一个更小的 state graph / DAG，每个状态只求一次。

### 2. 经典面试题映射

本节可映射到 `Climbing Stairs`、`House Robber`、`Coin Change`、`Unique Paths`、`Longest Increasing Subsequence`、`Edit Distance`、`Knapsack` 等高频题。

### 3. 工程中的体现

动态规划思想在工程中常见于资源调度、缓存优化、路径规划、文本纠错、版本 diff、序列比对、成本最小化等问题。很多时候工程师不会刻意说“我在写 DP”，但本质上仍是在做状态建模与最优子结构求解。

---

## 模块三：课程融合注记

### 1. 与 SJTU 数据结构的关系

DP 的状态表通常依赖数组、二维数组、哈希表等基础结构来存储。也就是说，SJTU 数据结构提供“状态存哪里”的工具，而 CS106B 强调“状态该如何定义、如何转移”。

### 2. 用 CS106L 现代 C++ 改写

现代 C++ 中可用 `vector`、`array`、`unordered_map`、`optional` 来表达 memo / dp；复杂状态可用 `tuple` 作为 key；局部递归常可用 lambda + capture 实现，使 top-down DP 更紧凑。

### 3. 与 SJTU 程设基础语法结合

DP 题经常暴露基础语法与实现细节问题：数组大小是否正确、下标从 0 还是 1 开始、边界条件是否覆盖、初始化是否合理、转移顺序是否会读到尚未准备好的值。这些都需要扎实的基础语法能力支持。

---

## 模块四：检测题目

### 1. 概念辨析题

动态规划与普通递归最本质的区别是什么？

<details><summary>参考答案</summary>

普通递归只负责把问题拆小，不会主动避免重复计算；动态规划则在发现重叠子问题后，通过 memoization 或 bottom-up 表格复用已有结果，从而显著降低复杂度。

</details>

### 2. 手写代码题

写出 `climbStairs(n)` 的 bottom-up DP 版本，允许每次爬 1 阶或 2 阶。

<details><summary>参考答案</summary>

```cpp
int climbStairs(int n) {
    if (n <= 1) return 1;
    vector<int> dp(n + 1, 0);
    dp[0] = 1;
    dp[1] = 1;
    for (int i = 2; i <= n; ++i) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }
    return dp[n];
}
```

</details>

### 3. 复杂度分析题

为什么带 memo 的 Fibonacci 时间复杂度是 `O(n)`，而朴素递归是指数级？请写出推导思路。

<details><summary>参考答案</summary>

朴素递归会不断分裂成两个子调用，且大量重复计算 `fib(k)`，因此递归树节点数呈指数增长。带 memo 后，每个状态 `0..n` 最多只会真正计算一次，每次计算只做常数级工作与查表，因此总时间复杂度为 `O(n)`，空间复杂度也为 `O(n)`。

</details>

### 4. 输出预测题

若 `dp[0]=1, dp[1]=1`，并用 `dp[i]=dp[i-1]+dp[i-2]` 计算到 `dp[4]`，最终 `dp[4]` 是多少？

<details><summary>参考答案</summary>

`dp[2]=2, dp[3]=3, dp[4]=5`，因此答案为 `5`。

</details>

### 5. 综合应用题

为什么很多最短路 / 最小代价类问题可以写成 DP，而有些又更适合图算法？

<details><summary>参考答案</summary>

若状态依赖方向明确、无环、转移顺序可自然确定，例如网格只能向右或向下，就很适合 DP；若状态之间存在一般图结构、可能有环、权重复杂，则往往更适合用 BFS、Dijkstra 等图算法。两者本质上都在做状态转移，但适用结构不同。

</details>

### 6. 易错陷阱题

判断正误：只要题目要求“最优”，就一定是 DP。

<details><summary>参考答案</summary>

错误。最优问题可能适合贪心、图算法、二分答案、搜索剪枝等多种方法。DP 需要额外满足最优子结构和重叠子问题等条件。

</details>

### 7. 易错陷阱题

为什么 DP 中“状态定义”往往比“转移公式”更重要？

<details><summary>参考答案</summary>

因为转移公式是建立在状态定义之上的。若状态含义不清，例如不知道 `dp[i]` 到底表示“前 i 个元素的答案”还是“以 i 结尾的答案”，后续转移、初始化、答案提取都会混乱。很多 DP 题的难点首先在于定义对的状态。

</details>
