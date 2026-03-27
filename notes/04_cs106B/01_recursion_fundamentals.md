# 01 Recursion Fundamentals：递归思维入门、调用栈与基础问题建模

> 参考覆盖基线：CS106B recursion 系列前半部分、section tracing 题、digital root / isEven / flood fill / human pyramid 等典型题型。  
> 本节定位：从“会写函数”进化到“会把问题压缩成更小的同类问题”。这正是 CS106B 算法思维的起点。

---

## 模块一：正文讲解

### 1. 为什么递归是 CS106B 的起点，而不是花哨技巧

在 SJTU 程序设计课程里，我们通常先学 `for`、`while`、数组、函数，解决问题的方式往往是“按步骤模拟”。这种训练非常重要，因为它培养了基础语法能力与控制流程意识。但到了 CS106B，课程目标开始变化：老师更关心的不是“你能不能把程序写出来”，而是“你能不能看出一个复杂问题内部隐藏着更小的同构子问题”。

递归的价值就在这里。它不是为了绕开循环，而是为了建立一种新的问题分解方式：先找最小可直接解决的情形，也就是 **base case**；再把一般情形拆成一个或多个更小的同类问题，也就是 **recursive case**；最后假设更小问题已经能被正确解决，再组合出当前问题答案。

这背后其实是一种“数学归纳式”的程序设计。你不再手工追踪所有步骤，而是设计一个规则，让系统在调用栈中自动展开与回收。和暴力法相比，最原始的思路常常是“把所有步骤一个个列出来”。递归则更像“定义规则 + 自动展开”。这让算法设计从机械模拟，提升到结构化分治。

### 2. 递归函数的三要素：信任、更小、终止

一个递归函数如果要写对，必须同时满足三个条件。第一，**信任递归调用**。很多初学者会不断怀疑“调用自己不会死循环吗？”其实递归不是魔法，它只是函数调用自己。你真正需要确认的是：这次调用是不是在解决“更小的同类问题”。

第二，**问题规模必须缩小**。例如把 `n` 变成 `n - 1`，把字符串变成去头或去尾后的子串，把二维网格中待处理区域缩小一圈。若规模没有严格变小，函数虽然写了递归形式，本质上却没有推进。

第三，**必须存在清晰终止条件**。base case 不能模糊，更不能依赖“应该差不多会停”。CS106B 的 tracing 题经常专门考这种错误：递归分支很多，但有一条路径永远到不了 base case，于是栈无限增长。

### 3. 从迭代到递归：以 `factorial` 为例建立直觉

阶乘是最常见的递归起点，因为数学定义天然递归：`n! = n * (n - 1)!`，且 `0! = 1`。

先看暴力迭代法，它体现的是“过程模拟”：

```cpp
#include <iostream>
using namespace std;

int factorialIterative(int n) {
    int result = 1;

    // 从 1 乘到 n，逐步累计答案
    for (int i = 1; i <= n; ++i) {
        result *= i;
    }

    return result;
}
```

递归写法则直接对应数学定义：

```cpp
#include <iostream>
using namespace std;

int factorial(int n) {
    // base case：最小问题可直接回答
    if (n == 0) {
        return 1;
    }

    // recursive case：把 n! 化成 n * (n - 1)!
    return n * factorial(n - 1);
}
```

#### 代码解析

- `if (n == 0)` 是终止条件；
- `factorial(n - 1)` 是更小的同类问题；
- 当前层只负责把“更小问题的答案”乘上 `n`；
- 真正的执行顺序是：一路调用到底，再从栈底逐层返回。

#### 调用栈示意

```text
factorial(4)
└── 4 * factorial(3)
    └── 3 * factorial(2)
        └── 2 * factorial(1)
            └── 1 * factorial(0)
                └── 1

回收：
factorial(0) = 1
factorial(1) = 1
factorial(2) = 2
factorial(3) = 6
factorial(4) = 24
```

#### 易错点

- 忘记写 base case；
- 写成 `return n * factorial(n);`，规模未缩小；
- 没有处理非法输入，如负数；
- 误以为递归返回值会“自动累加”，其实每层都要自己定义如何组合子问题答案。

### 4. `sumDigits`：从数位结构中直接推导递归式

CS106B 早期很喜欢用 `sumDigits`、`digitalRoot` 这类题目，因为它们能训练你看出“数位结构”而不是盲目循环。对十进制正整数 `n`，其各位数字和可以写成：

`sumDigits(n) = n % 10 + sumDigits(n / 10)`

因为：

- `n % 10` 取出最后一位；
- `n / 10` 去掉最后一位；
- 新问题规模显然更小。

```cpp
#include <iostream>
using namespace std;

int sumDigits(int n) {
    // 统一处理负数，避免符号影响求位数逻辑
    if (n < 0) {
        n = -n;
    }

    // base case：个位数本身就是答案
    if (n < 10) {
        return n;
    }

    // 取最后一位 + 剩余部分的各位和
    return n % 10 + sumDigits(n / 10);
}
```

#### 递归树示意

```text
sumDigits(4827)
= 7 + sumDigits(482)
      = 7 + 2 + sumDigits(48)
              = 7 + 2 + 8 + sumDigits(4)
                      = 7 + 2 + 8 + 4
                      = 21
```

#### 与暴力法对比

暴力法一般写成 `while (n > 0) { sum += n % 10; n /= 10; }`。这种写法适合考试快写；递归写法则更凸显“最后一位 + 剩余部分”的结构分解。CS106B 更看重后者，因为它训练你对问题结构的敏感度。

#### 易错点

- base case 写成 `if (n == 0) return 0;` 也能工作，但要想清楚与输入 `0` 的关系；
- 没处理负数时，某些实现里 `%` 和 `/` 会让逻辑变乱；
- 误把 `n / 10` 写成 `10 / n`。

### 5. 字符串递归：palindrome 的“首尾缩减”模型

回文串判断是最经典的“首尾缩减”模型：若首字符不等于尾字符，直接 `false`；若首尾相等，则问题缩小为中间子串是否为回文。

```cpp
#include <iostream>
#include <string>
using namespace std;

bool isPalindrome(const string& s, int left, int right) {
    // base case：区间长度为 0 或 1，一定是回文
    if (left >= right) {
        return true;
    }

    // 若首尾不相等，直接失败
    if (s[left] != s[right]) {
        return false;
    }

    // 继续检查中间部分
    return isPalindrome(s, left + 1, right - 1);
}

bool isPalindrome(const string& s) {
    return isPalindrome(s, 0, static_cast<int>(s.size()) - 1);
}
```

#### ASCII 缩减图示

```text
"level"
 l   l   -> 相等，缩小到 "eve"
  e e    -> 相等，缩小到 "v"
    v    -> base case
```

#### 代码解析

- 用 `left/right` 描述子问题边界，比不断 `substr` 更高效；
- 这体现了 CS106B 思想与 CS106L 工程意识的结合；
- 子问题是“更短的中间区间”，完全符合递归设计。

#### 易错点

- 直接在递归中使用 `s.substr(1, s.size() - 2)`，逻辑虽对，但隐藏了额外拷贝；
- 忘记考虑空串；
- `right` 是下标，不是长度。

### 6. 二维递归：flood fill 让“邻居扩展”第一次出现

当递归进入二维网格时，算法思维会突然提升一个层级。因为此时你处理的不是线性序列，而是一个状态空间。CS106B 中的 `flood fill`、maze、contagion、blob counting 都属于这类模型。

问题思想是：从一个格子出发；若该格子越界、已访问、颜色不匹配，则停止；否则标记当前格子，并向四个方向继续扩展。

```cpp
#include <iostream>
#include <vector>
using namespace std;

void floodFill(vector<vector<int>>& image, int r, int c, int oldColor, int newColor) {
    int rows = static_cast<int>(image.size());
    int cols = static_cast<int>(image[0].size());

    // base case 1：越界
    if (r < 0 || r >= rows || c < 0 || c >= cols) {
        return;
    }

    // base case 2：不是目标颜色
    if (image[r][c] != oldColor) {
        return;
    }

    // base case 3：oldColor == newColor 时避免无限递归
    if (image[r][c] == newColor) {
        return;
    }

    // 先修改当前格子，等价于“标记 visited”
    image[r][c] = newColor;

    floodFill(image, r - 1, c, oldColor, newColor);
    floodFill(image, r + 1, c, oldColor, newColor);
    floodFill(image, r, c - 1, oldColor, newColor);
    floodFill(image, r, c + 1, oldColor, newColor);
}
```

#### 状态扩展图示

```text
起点 (2,2)
        (2,2)
       /  |  |  \
  (1,2)(3,2)(2,1)(2,3)
```

#### 与暴力法对比

若用暴力法，你可能会想到“反复扫描整个矩阵，凡是和目标相邻的就改色”，这会写得笨重且效率不稳定。递归 flood fill 则天然沿着连通块边界扩展，更接近图搜索本质。

#### 易错点

- 忘记越界判断；
- 没有“已访问”机制，导致来回往返；
- `oldColor == newColor` 时不提前处理，可能无限循环。

### 7. tracing：学会“读递归”比“写递归”更关键

CS106B 的 section 和考试里，递归 tracing 占比很高。读递归时应遵循两个原则：第一，不要试图同时盯住所有层，只看当前函数这一层做什么；第二，把递归调用视为黑盒，假设它会返回正确答案。

例如：

```cpp
int mystery(int n) {
    if (n <= 1) return 1;
    return mystery(n / 2) + mystery(n / 2);
}
```

对 `mystery(8)`，不要急着展开全部树。先看递推：`mystery(8) = 2 * mystery(4) = 4 * mystery(2) = 8 * mystery(1) = 8`。

#### 递归树示意

```text
m(8)
├── m(4)
│   ├── m(2)
│   │   ├── m(1)
│   │   └── m(1)
│   └── m(2)
└── m(4)
```

这里开始出现递归树的概念，后续分析复杂度、分治、回溯、动态规划都会用到它。

### 8. 递归的代价：优雅写法不等于高效

递归思想优雅，但并不自动高效。代价主要来自两部分：调用栈空间，以及重复子问题。例如 Fibonacci 的朴素递归：

```cpp
int fib(int n) {
    if (n <= 1) {
        return n;
    }
    return fib(n - 1) + fib(n - 2);
}
```

它的定义漂亮，但存在大量重复计算：

```text
fib(5)
├── fib(4)
│   ├── fib(3)
│   │   ├── fib(2)
│   │   └── fib(1)
│   └── fib(2)
└── fib(3)
```

`fib(3)`、`fib(2)` 被多次重复求解。这里埋下了后面 dynamic programming 的伏笔：递归教我们“怎么拆”，DP 教我们“拆过的别再算第二遍”。

---

## 模块二：深度拓展

### 1. Stanford 风格的递归变体与扩展

Stanford CS106B 不满足于“写个阶乘”。它更强调递归的多种形态：single recursion、binary recursion、multiple recursion、implicit recursion over structures、backtracking recursion。这种分类很有价值，因为它让你看到：递归不是一个题型，而是一整套问题建模语言。

### 2. 经典面试题映射

本节基础递归思想可直接映射到很多面试高频题：`sumDigits` 对应数位拆解前置思维；palindrome 对应双指针与边界思维；flood fill 对应 `Number of Islands`、`Surrounded Regions`；Fibonacci tracing 对应复杂度分析与 memoization 切入点。

### 3. 工程中的体现

在真实工程里，递归不一定总是显式写成函数调用，但其思想无处不在：文件系统目录遍历，本质上是树形递归；UI 组件树渲染，本质上是结构递归；编译器解析表达式，本质上是递归下降；图像区域填充，本质上是 flood fill / graph search。

---

## 模块三：课程融合注记

### 1. 与 SJTU 程序设计（C++）的关系

SJTU 程设里你学到的是：函数怎么写、参数怎么传、返回值怎么处理。递归正是这些基础能力的综合应用。若没有扎实的函数定义、值传递 / 引用传递、局部变量生命周期理解，递归极易写乱。

### 2. 与 SJTU 数据结构的关系

递归并不只是一个“语法技巧”，它为后续树、图、分治、动态规划提供统一语言。SJTU 数据结构里学到的树遍历、图遍历，很多本质上都建立在递归分解之上。可以说，数据结构提供“问题载体”，CS106B 递归提供“处理方式”。

### 3. 与 CS106L 现代 C++ 的关系

用 CS106L 视角看，递归代码还可以做得更现代：字符串递归尽量传 `const string&`，避免拷贝；容器递归尽量传引用；需要可选结果时可用 `std::optional`；若涉及树节点所有权，可用 `unique_ptr` 管理资源。

### 4. CS106B 与应试思维的互补

SJTU 应试训练通常强调“快、稳、能过样例”；CS106B 则追问“为什么这个问题可以这样拆”。二者并不冲突。真正强的同学，应该既能快速写出循环版本应试代码，也能看出其背后的递归结构，从而为更高级算法做准备。

---

## 模块四：检测题目

### 1. 概念辨析题

递归函数中的 base case 和 recursive case 各自承担什么作用？为什么二者缺一不可？

<details><summary>参考答案</summary>

`base case` 用于处理最小规模、可直接求解的问题，保证递归能够终止；`recursive case` 用于把当前问题化为更小的同类问题，保证递归能够推进。若没有 base case，递归不会停止；若没有 recursive case，递归就无法把一般情形转换为可求解的小问题。

</details>

### 2. 手写代码题

请写出一个递归函数 `int digitCount(int n)`，返回整数 `n` 的十进制位数，要求正确处理 `0` 和负数。

<details><summary>参考答案</summary>

```cpp
int digitCount(int n) {
    if (n < 0) n = -n;
    if (n < 10) return 1;
    return 1 + digitCount(n / 10);
}
```

</details>

### 3. 复杂度分析题

设递归函数满足 `T(n) = T(n - 1) + O(1)`，且 `T(1) = O(1)`。请写出完整推导，说明其时间复杂度。

<details><summary>参考答案</summary>

展开递推式：

```text
T(n) = T(n - 1) + c
     = T(n - 2) + 2c
     = ...
     = T(1) + (n - 1)c
```

由于 `T(1) = O(1)`，所以 `T(n) = O(n)`。

</details>

### 4. 输出预测题

下面代码输出什么？

```cpp
void printStars(int n) {
    if (n == 0) return;
    cout << "[" << n << "]";
    printStars(n - 1);
    cout << "(" << n << ")";
}

int main() {
    printStars(3);
}
```

<details><summary>参考答案</summary>

输出为：

```text
[3][2][1](1)(2)(3)
```

因为递归调用前的输出按下降顺序打印，递归返回后的输出按回收顺序打印。

</details>

### 5. 综合应用题

如果让你判断一个二维字符网格中是否存在由相邻格组成的某个连通区域，为什么递归往往比“反复扫描整个矩阵”更自然？

<details><summary>参考答案</summary>

因为连通区域本身具有“从一个格子扩展到相邻格，再扩展到更远相邻格”的递归结构。递归可以直接表达“访问当前格，然后访问所有合法邻居”的定义，不需要手工写多轮外层扫描来模拟传播过程。这种写法更贴近问题结构，也更容易推广到图搜索问题。

</details>

### 6. 易错陷阱题

判断正误：只要递归函数里写了 `if`，它就一定会终止。

<details><summary>参考答案</summary>

错误。是否终止不取决于有没有 `if`，而取决于是否存在某条执行路径必然到达 base case，且每次递归调用都在朝 base case 缩小规模。如果某分支始终不减小问题规模，即使有 `if` 也可能无限递归。

</details>

### 7. 易错陷阱题

为什么下面的 palindrome 递归写法虽然逻辑正确，却可能不够好？

```cpp
bool isPalindrome(string s) {
    if (s.size() <= 1) return true;
    if (s.front() != s.back()) return false;
    return isPalindrome(s.substr(1, s.size() - 2));
}
```

<details><summary>参考答案</summary>

问题在于 `substr` 每次都会构造一个新的字符串对象，产生额外时间和空间开销。更高效的写法是传 `const string&` 配合左右边界 `left/right`，只缩小问题范围而不拷贝字符串内容。这体现了 CS106B 算法思想与 CS106L 现代 C++ 工程意识的结合。

</details>
