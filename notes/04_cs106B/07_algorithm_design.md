# 07 Algorithm Design：从会做题到会设计解法

> 参考覆盖基线：CS106B 中关于 problem solving、algorithmic strategies、trade-offs、optimization、reduction、search vs greedy vs DP 等综合性思维。  
> 本节定位：不再把算法看成零散技巧，而是形成“面对新题如何选模型、构思解法、分析复杂度”的整体方法论。

---

## 模块一：正文讲解

### 1. 为什么 algorithm design 是 CS106B 的真正终点

前面几章你已经学了 recursion、backtracking、sorting、searching、pointer structures、graph、dynamic programming。如果把这些内容只当作若干独立知识点，很容易出现一个问题：每道题都像新题，每次都要从零开始猜。CS106B 更想培养的，其实是 algorithm design 的能力——看到问题后，不是立刻写代码，而是先判断问题属于哪一类、哪种结构可以利用、哪种策略可能有效、什么复杂度才可接受。

也就是说，本章讨论的不是某一个具体算法，而是“如何发明、筛选、修正算法”。这正是从会做题走向会设计算法的关键一步。

### 2. 设计算法的第一步：先做建模，而不是先写代码

很多初学者一拿到题目就开始想循环怎么写、数组怎么开、函数怎么命名。但真正高质量的解法往往在写代码前就已经决定了成败。首先要问的是：

- 输入规模有多大？
- 数据之间的关系是什么？是线性的、树形的、图状的、区间的、集合选择的？
- 题目要求求可行解、所有解、最优解，还是计数？
- 是否存在单调性、有序性、重复子问题、局部贪心性质？

这些问题决定你应优先考虑 binary search、greedy、backtracking、graph search 还是 DP。算法设计的本质不是“会多少模板”，而是“会不会把题目映射到正确模型”。

### 3. 从暴力法出发：baseline 永远有价值

CS106B 很强调一个健康习惯：先想 brute force，再逐步优化。因为没有 baseline，你就很难知道自己优化了什么。

例如在“找数组中两数之和等于 target”问题里：

- 暴力法：双重循环枚举所有二元组；
- 优化方向 1：排序 + 双指针；
- 优化方向 2：哈希表记录补数。

先有暴力法，才能清楚看到：优化究竟是靠减少比较次数、利用结构、还是增加空间换时间。

```cpp
#include <vector>
using namespace std;

bool twoSumBruteForce(const vector<int>& nums, int target) {
    for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
        for (int j = i + 1; j < static_cast<int>(nums.size()); ++j) {
            if (nums[i] + nums[j] == target) {
                return true;
            }
        }
    }
    return false;
}
```

#### 代码解析

- 这是最直接的正确解；
- 时间复杂度是 `O(n^2)`；
- 它的价值不在于最终采用，而在于提供比较基准。

### 4. 常见设计策略一：分治（divide and conquer）

当一个问题能拆成若干规模更小、彼此相对独立的子问题，并且子问题结果能够合并时，分治往往是首选。例如 merge sort。

```cpp
#include <vector>
using namespace std;

int mergeCount(const vector<int>& left, const vector<int>& right) {
    int i = 0, j = 0, count = 0;
    while (i < static_cast<int>(left.size()) && j < static_cast<int>(right.size())) {
        if (left[i] <= right[j]) {
            ++i;
        } else {
            count += static_cast<int>(left.size()) - i;
            ++j;
        }
    }
    return count;
}

int countInversions(vector<int> nums) {
    if (nums.size() <= 1) return 0;

    int mid = static_cast<int>(nums.size()) / 2;
    vector<int> left(nums.begin(), nums.begin() + mid);
    vector<int> right(nums.begin() + mid, nums.end());

    int ans = countInversions(left) + countInversions(right);
    ans += mergeCount(left, right);
    return ans;
}
```

上面的代码只展示分治视角：把整体问题拆小，再在合并阶段提取信息。尽管严格实现 inversion counting 还需要在 merge 过程中同步排序，但它很好说明一个设计思想：有时真正难点不在“把问题拆开”，而在“如何利用合并阶段”。

#### 易错点

- 误把有重叠子问题的问题写成分治，结果重复计算严重；
- 只会拆，不会合并；
- 忽略递归深度与辅助空间开销。

### 5. 常见设计策略二：greedy（贪心）

贪心法的核心不是“每次选当前最大 / 最小”，而是：是否存在一种局部最优选择，可以保证导向全局最优。它的魅力在于实现简洁、效率高，但难点在于正确性证明。

以区间调度为例：给定若干区间，最多能选多少个互不重叠区间？经典策略是按结束时间排序，每次优先选结束最早的区间。

```cpp
#include <algorithm>
#include <vector>
using namespace std;

struct Interval {
    int start;
    int end;
};

int maxNonOverlapping(vector<Interval> intervals) {
    sort(intervals.begin(), intervals.end(), [](const Interval& a, const Interval& b) {
        return a.end < b.end;
    });

    int count = 0;
    int currentEnd = -1e9;

    for (const auto& interval : intervals) {
        if (interval.start >= currentEnd) {
            ++count;
            currentEnd = interval.end;
        }
    }
    return count;
}
```

#### 代码解析

- 核心不是排序本身，而是排序后形成了“结束早更优”的结构；
- 每次尽量留出更多未来空间；
- 贪心法常常来自交换论证（exchange argument）。

#### 与暴力法对比

暴力会尝试所有区间子集；贪心通过结构性质，直接锁定一条高效选择路径。

### 6. 常见设计策略三：backtracking 与 constraint search

如果问题要求找所有解、验证可行性，且当前每一步存在多个离散选择，backtracking 往往很自然。例如 N 皇后、数独、单词搜索。

```cpp
#include <cmath>
#include <vector>
using namespace std;

bool safe(const vector<int>& queens, int row, int col) {
    for (int r = 0; r < row; ++r) {
        int c = queens[r];
        if (c == col || abs(c - col) == abs(r - row)) {
            return false;
        }
    }
    return true;
}

bool placeQueens(vector<int>& queens, int row, int n) {
    if (row == n) return true;

    for (int col = 0; col < n; ++col) {
        if (safe(queens, row, col)) {
            queens[row] = col;
            if (placeQueens(queens, row + 1, n)) {
                return true;
            }
            queens[row] = -1;
        }
    }
    return false;
}
```

#### 设计要点

- state 是什么？这里是“前几行皇后摆放结果”；
- choice 是什么？这里是“当前行放哪个列”；
- prune 是什么？这里是“是否冲突”。

这说明 algorithm design 中最重要的不是背模板，而是能否快速识别：当前题目到底是在做搜索、优化，还是结构遍历。

### 7. 常见设计策略四：dynamic programming

如果递归搜索中出现明显重叠子问题，DP 往往比纯 backtracking 更优。以 0/1 knapsack 为例：每个物品选或不选，听起来像回溯；但若状态只与“考虑到第几个物品、剩余容量多少”有关，就能转成 DP。

```cpp
#include <algorithm>
#include <vector>
using namespace std;

int knapsack(const vector<int>& weight,
             const vector<int>& value,
             int capacity) {
    int n = static_cast<int>(weight.size());
    vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));

    for (int i = 1; i <= n; ++i) {
        for (int c = 0; c <= capacity; ++c) {
            dp[i][c] = dp[i - 1][c];
            if (c >= weight[i - 1]) {
                dp[i][c] = max(dp[i][c],
                               dp[i - 1][c - weight[i - 1]] + value[i - 1]);
            }
        }
    }
    return dp[n][capacity];
}
```

#### 关键理解

- 回溯视角：对每个物品做“选 / 不选”；
- DP 视角：相同 `(i, c)` 状态会反复出现，因此可复用；
- 这就是从搜索到状态设计的升级。

### 8. 常见设计策略五：reduction，把新问题化成旧问题

高级算法思维常常体现在 reduction。也就是说，不是每次都发明新算法，而是把新题转换成熟悉的问题。

例如：

- “最少编辑次数”可转成字符串 DP；
- “课程是否能上完”可转成有向图判环 / topo sort；
- “页面最短跳转”可转成无权图 BFS；
- “区间是否冲突”可转成排序后扫描。

真正强的算法设计者，不是题库背得多，而是看到陌生表述时，能迅速完成 reduction。

### 9. 复杂度预算：算法设计不是只求正确，还要可运行

设计算法时必须先估算复杂度预算。例如：

- `n = 10^5`，`O(n^2)` 通常不可接受；
- `n = 20`，指数搜索可能反而可行；
- 状态数若是 `n * m`，DP 通常可行；
- 图有 `V` 个点、`E` 条边时，`O(V + E)` 常是理想级别。

这意味着算法选择不仅由“问题长什么样”决定，还由“输入规模允许什么样的代价”决定。

#### 复杂度决策图示

```text
看到题目
   |
   v
先估 n 的量级
   |
   +--> n 很小：可考虑 backtracking / subset search
   |
   +--> n 中等且有重叠：考虑 DP
   |
   +--> n 很大且有顺序/单调：考虑 sort / greedy / binary search
   |
   +--> 是状态连接问题：考虑 graph search
```

### 10. 正确性证明意识：不是“感觉对”，而是“为什么对”

CS106B 和应试课最大的不同之一，是它鼓励你解释算法为什么正确。特别是 greedy 和 pruning，如果没有证明，很容易写出“看起来合理、其实错误”的解法。

常见证明思路包括：

- 归纳法：递归 / DP 特别常见；
- 循环不变量：排序、扫描、双指针常见；
- 反证法：证明某种坏情况不可能出现；
- 交换论证：greedy 常用。

算法设计成熟的标志之一，就是你不仅能写出代码，还能解释：为什么一定不会漏解、不会错解、复杂度为何如此。

---

## 模块二：深度拓展

### 1. Stanford 专属：problem solving 比模板更重要

Stanford 风格很少把算法教学停留在“这题属于某模板，所以照抄”。它更强调：读题后先从暴力思路出发，再逐步发现结构、提出假设、验证策略、修正边界。也就是说，课程真正训练的是 algorithmic thinking，而不是题型分类记忆。

### 2. 经典面试题映射

本节综合映射到 `Two Sum`、`Interval Scheduling`、`Course Schedule`、`N-Queens`、`Knapsack`、`Word Ladder`、`Merge Intervals`、`Search in Rotated Sorted Array` 等题。重点不是这些题本身，而是它们分别代表 hashing、greedy、graph、backtracking、DP、sorting + structure 等策略类别。

### 3. 工程中的体现

工程里的算法设计往往体现在：缓存策略设计、推荐排序、任务调度、日志聚合、构建依赖、路径规划、查询优化。真实系统很少直接问“你会不会 LIS”，但会频繁要求你在复杂约束下挑选合适策略并权衡时间、空间、实现复杂度与可维护性。

---

## 模块三：课程融合注记

### 1. 与 SJTU 数据结构的关系

SJTU 数据结构像是给你一套“工具箱”：数组、链表、树、堆、图、哈希表。CS106B 的 algorithm design 则进一步教你：面对问题时如何选工具、如何组合工具、如何根据结构和复杂度预算决策。没有数据结构，算法无处落地；没有算法设计，数据结构只是静态名词。

### 2. 用 CS106L 现代 C++ 改写

现代 C++ 让算法设计更聚焦思想而不是杂务。例如：`std::sort`、`std::lower_bound`、`std::priority_queue`、ranges、lambda comparator、`unordered_map`、`optional`、`tuple`、smart pointers 等，都能减少样板代码，让你把精力放在建模与策略选择上。

### 3. 与 SJTU 程设基础语法结合

再好的算法设计也必须落到准确实现上：边界条件、类型选择、引用传递、容器操作、递归终止条件、循环变量、复杂度分析表达，全都依赖扎实的基础语法。SJTU 程设训练“写得出来”，CS106B 训练“为何这样设计”。两者结合，才真正完整。

---

## 模块四：检测题目

### 1. 概念辨析题

algorithm design 与单纯“会写几个经典算法”最核心的区别是什么？

<details><summary>参考答案</summary>

会写经典算法只说明你知道一些现成工具；algorithm design 更强调面对新问题时，能够从问题建模、结构识别、复杂度预算、策略选择、正确性论证等角度，自主构造合适解法。

</details>

### 2. 手写代码题

请写出一个利用排序后线性扫描判断数组中是否存在重复元素的函数。

<details><summary>参考答案</summary>

```cpp
bool containsDuplicate(vector<int> nums) {
    sort(nums.begin(), nums.end());
    for (int i = 1; i < (int)nums.size(); ++i) {
        if (nums[i] == nums[i - 1]) {
            return true;
        }
    }
    return false;
}
```

</details>

### 3. 复杂度分析题

若某题先排序 `O(n log n)`，再线性扫描 `O(n)`，为什么总复杂度仍写作 `O(n log n)`？请写出完整说明。

<details><summary>参考答案</summary>

总复杂度为 `O(n log n) + O(n)`。在渐进表示中，增长更快的主导项决定整体量级。由于 `n log n` 比 `n` 增长更快，因此总复杂度记为 `O(n log n)`。

</details>

### 4. 输出预测题

若区间集合按结束时间从小到大排序后为 `[(1,2), (2,3), (1,4), (3,5)]`，按“能选就选”的 greedy 策略最多选几个？

<details><summary>参考答案</summary>

可选 `(1,2)`、`(2,3)`、`(3,5)`，共 `3` 个。

</details>

### 5. 综合应用题

当你拿到一道新题时，为什么建议先想暴力法，再想优化？

<details><summary>参考答案</summary>

因为暴力法通常最容易保证正确，能帮助我们理解问题边界与搜索空间；在此基础上再观察重复计算、结构性质、单调性、有序性、剪枝机会，优化方向会更清晰。没有 baseline，很多“优化”其实只是拍脑袋。

</details>

### 6. 易错陷阱题

判断正误：只要一个算法跑得快，它就是好算法，是否容易证明正确并不重要。

<details><summary>参考答案</summary>

错误。一个快但不可靠、无法论证正确性的算法，在课程、面试和工程里都风险很大。算法设计不仅追求效率，也要求正确性、可解释性和可维护性。

</details>

### 7. 易错陷阱题

为什么很多题目不能只靠“看起来最顺手的模板”直接开写？

<details><summary>参考答案</summary>

因为同一题目表面现象可能误导你。例如看见网格不一定就是 DP，看见树不一定只用递归，看见“最优”不一定就是 DP。若不先做建模与复杂度预算，容易把问题套进错误模板，导致复杂度过高或逻辑不成立。

</details>
