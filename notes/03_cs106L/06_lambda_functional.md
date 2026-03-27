# 06 Lambda & Functional Style：谓词、闭包、STL 算法协作

> 参考覆盖：CS106L `WL8_Functions`，并延续模板 / 算法一节中的 predicate 与 higher-order style。  
> 核心目标：理解 lambda 不是“匿名函数语法糖”这么简单，而是现代 C++ 把行为当作值传递、与算法组合的关键工具。

---

## 模块一：正文讲解

### 1. 为什么需要 lambda

在模板与算法一节里，我们已经看到：`count_if`、`find_if`、`all_of` 等算法需要一个“判断规则”。如果每一种规则都单独写成普通函数，代码会很分散，而且难以使用局部上下文。

例如：

```cpp
bool is_even(int x) {
    return x % 2 == 0;
}
```

这对简单规则还行，但一旦规则依赖某个局部变量，比如 `limit`，普通函数就很别扭。CS106L 因此引入 **lambda function**：在需要的地方即时定义一个可调用对象。

```cpp
#include <iostream>

int main() {
    auto print_int = [](int x) {
        std::cout << x << std::endl;
    };

    print_int(5);
    print_int(7);
}
```

定义上，lambda 是一种匿名可调用对象表达式。它会生成一个闭包类型（closure type）的对象，这个对象可以像函数一样被调用。

易错点：

- 以为 lambda 真的是“没有类型”；实际上它有编译器生成的闭包类型；
- 误以为 lambda 只能用一次。其实它可以赋给变量、传给算法、作为返回值等。

---

### 2. lambda 基本语法

CS106L 给出的经典结构是：

```cpp
[capture](parameters) {
    // body
}
```

示例：

```cpp
auto square = [](int x) {
    return x * x;
};
```

各部分含义：

- `[]`：capture clause，决定从外层作用域带入哪些变量；
- `(int x)`：参数列表；
- `{ return x * x; }`：函数体；
- 返回类型通常可由编译器自动推导。

易错点：

- 写错 capture 位置；
- 把 `[]` 省掉，以为像普通函数一样定义；
- lambda 体复杂时忘记 `return` 导致推导失败。

---

### 3. capture：lambda 最关键的能力

CS106L 特别强调 capture，因为它解决了“普通函数指针泛化能力差”的问题。lambda 可以把外部局部变量带进自己的作用域中。

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    int limit = 5;
    std::vector<int> nums{1, 3, 5, 7, 9};

    int count = std::count_if(nums.begin(), nums.end(),
        [limit](int val) {
            return val < limit;
        }
    );

    std::cout << count << std::endl; // 2
}
```

代码解析：

- `[limit]` 表示把外部变量 `limit` 按值捕获；
- lambda 内部可以使用它；
- 这样我们不需要额外设计全局变量或复杂函数对象。

常见 capture 形式：

- `[x]`：按值捕获 `x`；
- `[&x]`：按引用捕获 `x`；
- `[=]`：按值捕获所有用到的外部变量；
- `[&]`：按引用捕获所有用到的外部变量；
- `[&, x]`：默认按引用，但 `x` 按值。

易错点：

- 不清楚按值 / 按引用捕获的生命周期影响；
- 滥用 `[&]`，导致闭包持有悬垂引用风险；
- 在需要修改外部变量时却按值捕获。

---

### 4. 按值捕获与按引用捕获的区别

这是 lambda 最容易考也最容易出 bug 的点。

```cpp
#include <iostream>

int main() {
    int x = 10;

    auto byValue = [x]() {
        std::cout << x << std::endl;
    };

    auto byRef = [&x]() {
        std::cout << x << std::endl;
    };

    x = 20;
    byValue(); // 10
    byRef();   // 20
}
```

底层原理：

- 按值捕获：闭包对象内部保存一份副本；
- 按引用捕获：闭包内部本质上引用外部对象；
- 因此后者能看到外部变化，但也更依赖外部生命周期。

易错点：

- 把按值捕获当成“动态绑定”；
- 返回一个按引用捕获局部变量的 lambda，形成悬垂引用。

---

### 5. lambda 与 STL algorithms 的协作

CS106L 讲完 lambda 后立即连接到 STL，说明它最典型的用途就是与算法库组合。

#### `count_if`

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> nums{1, 2, 3, 4, 5, 6};

    int cnt = std::count_if(nums.begin(), nums.end(),
        [](int x) {
            return x % 2 == 1;
        }
    );

    std::cout << cnt << std::endl; // 3
}
```

#### `find_if`

```cpp
auto it = std::find_if(nums.begin(), nums.end(),
    [](int x) {
        return x > 4;
    }
);
```

#### `sort` 自定义比较器

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> nums{5, 1, 4, 2, 3};

    std::sort(nums.begin(), nums.end(),
        [](int a, int b) {
            return a > b; // 降序排序
        }
    );

    for (int x : nums) std::cout << x << ' '; // 5 4 3 2 1
}
```

易错点：

- 比较器不满足严格弱序，导致 `sort` 行为异常；
- 在谓词中产生副作用，降低可读性。

---

### 6. 泛型 lambda

CS106L slides 里出现了 `[](auto val) { ... }`，这正是现代 C++ 的泛型 lambda。它能像模板函数一样，根据调用参数类型生成合适版本。

```cpp
#include <iostream>

int main() {
    auto printTwice = [](auto value) {
        std::cout << value << " " << value << std::endl;
    };

    printTwice(10);
    printTwice(std::string("hi"));
}
```

底层理解：泛型 lambda 的 `operator()` 本质上是模板化的。

易错点：

- 过度使用 `auto` 参数，导致接口意图模糊；
- 忽略某些操作对类型的隐含要求。

---

### 7. `mutable` 与修改按值捕获副本

默认情况下，按值捕获的变量在 lambda 体内被视作只读。如果想修改捕获的副本，需要 `mutable`。

```cpp
#include <iostream>

int main() {
    int x = 10;

    auto f = [x]() mutable {
        x += 5; // 修改的是闭包里的副本
        std::cout << x << std::endl;
    };

    f();            // 15
    std::cout << x; // 10
}
```

这说明 `mutable` 并不会让外部变量可变，它只是允许修改闭包内部那份拷贝。

易错点：

- 误以为 `mutable` 会改外部对象；
- 在并发或复杂状态代码中滥用带状态 lambda，降低可维护性。

---

## 模块二：深度拓展

### 1. 工程中的应用场景

#### 自定义排序 / 过滤规则

业务里“按某字段排序”“筛选满足规则的数据”大量出现，lambda 可以把规则紧贴使用地点表达，减少分散定义。

#### 异步 / 回调

现代 C++ 异步框架、GUI、事件系统、线程池都会大量用 lambda 作为回调。

#### 局部封装小逻辑

如果一个小函数只在当前函数中用一次，定义命名普通函数往往不划算，用 lambda 更自然。

---

### 2. C++ 标准演进

- **C++11**：lambda 首次引入，支持基本捕获；
- **C++14**：泛型 lambda（`auto` 参数）大幅提升实用性；
- **C++17**：`constexpr lambda`、与结构化绑定等特性协作更自然；
- **C++20**：模板参数列表 lambda、ranges 生态配合，使函数式风格更完整。

---

### 3. 与 Python / Java 的对比理解

#### 对比 Python

- Python 有 `lambda`，但语法受限，只能写单表达式；
- C++ lambda 更像完整匿名函数对象，可捕获、可推导、可 inline 到算法里；
- Python 闭包语义更动态，C++ 捕获方式更显式、可控。

#### 对比 Java

- Java lambda 也常用于 Stream API；
- 但 Java 闭包捕获通常要求 effectively final；
- C++ 对捕获方式控制更细，既能值捕获又能引用捕获，灵活性更高，也更危险。

---

## 模块三：课程融合注记

### 1. STL 如何对应 SJTU 数据结构的手写实现

SJTU 数据结构题常要求“遍历容器时统计满足某条件的元素”。传统写法会手写循环与 if。CS106L 通过 lambda + algorithms 告诉你：**条件本身也可以抽象成参数**。这是一种比“只封装数据结构”更高一层的抽象。

### 2. 现代特性如何让 CS106B 算法写法更简洁

CS106B 中常见：排序边、筛选邻居、判断状态合法性。用 lambda 后，这些逻辑可以贴着算法写：

```cpp
sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
    return a.weight < b.weight;
});
```

这样比单独到处定义比较器类或函数更直观。

### 3. 模板 / 泛型如何扩展 SJTU 程设的 OOP 思维

lambda 让“行为”也像对象一样可传递。它和模板结合后，很多接口不必依赖继承层次中的虚函数来表达“策略”，而是可以用参数化可调用对象表达。对只学过传统 OOP 的同学，这是一种重要范式升级。

---

## 模块四：检测题目

### 1. 概念辨析题

lambda 是否真的“没有类型”？

<details><summary>参考答案</summary>

不是。lambda 会生成编译器定义的闭包类型，只是这个类型通常没有易写的名字，所以我们常用 `auto` 接收它。

</details>

### 2. 手写代码题

使用 `std::count_if` 和 lambda 统计 `vector<int>` 中大于 10 的元素个数。

<details><summary>参考答案</summary>

```cpp
#include <algorithm>
#include <vector>

int countGreaterThan10(const std::vector<int>& nums) {
    return std::count_if(nums.begin(), nums.end(),
        [](int x) {
            return x > 10;
        }
    );
}
```

</details>

### 3. 复杂度分析题

对长度为 `n` 的 `vector<int>` 执行 `std::count_if(begin, end, pred)`，时间复杂度是多少？lambda 会改变复杂度吗？

<details><summary>参考答案</summary>

时间复杂度是 O(n)，因为算法需要遍历每个元素一次。lambda 不改变渐进复杂度，它只是提供每个元素上的判断逻辑。

</details>

### 4. 输出预测题

下面程序输出什么？

```cpp
#include <iostream>
using namespace std;

int main() {
    int x = 10;
    auto f = [x]() { cout << x << endl; };
    x = 20;
    f();
}
```

<details><summary>参考答案</summary>

输出：

```cpp
10
```

因为 `[x]` 是按值捕获，在创建 lambda 时已经复制了一份 `x`。

</details>

### 5. 综合应用题

为什么普通函数指针在表达“依赖局部变量的规则”时不如 lambda？

<details><summary>参考答案</summary>

普通函数指针本身不携带局部环境，不能直接记住某个 `limit`、`threshold` 等运行时局部变量；lambda 可以通过 capture 把这些外部信息封进闭包对象中，因此更灵活。

</details>

### 6. 易错陷阱题

为什么下面代码可能危险？

```cpp
auto makeFunc() {
    int x = 10;
    return [&x]() { return x; };
}
```

<details><summary>参考答案</summary>

因为返回的 lambda 按引用捕获了局部变量 `x`，而 `x` 在 `makeFunc` 返回后已经销毁。闭包内部形成悬垂引用，后续调用属于未定义行为。

</details>

### 7. 易错陷阱题

`mutable` 的作用是什么？它修改的是谁？

<details><summary>参考答案</summary>

`mutable` 允许在 lambda 体内修改按值捕获的成员副本。它修改的是闭包对象内部保存的副本，不是外部原变量。

</details>
