# 07 Move Semantics & Rvalue：从“复制资源”到“转移所有权”

> 参考覆盖：CS106L `WL13_SMF`、`WL14-Move`。  
> 本节重点：理解 special member functions、lvalue/rvalue、`std::move`、move constructor / move assignment 之间的逻辑链，而不是把 move 只记成“提高性能的黑魔法”。

---

## 模块一：正文讲解

### 1. special member functions：复制语义的起点

CS106L 在 move semantics 前，先讲了 special member functions（SMF）。它们通常由编译器自动生成，包括：

- default constructor
- copy constructor
- copy assignment operator
- destructor

定义上，这些函数决定了对象如何被创建、复制、赋值和销毁。

```cpp
#include <iostream>

class Simple {
public:
    Simple() { std::cout << "default ctor\n"; }
    Simple(const Simple&) { std::cout << "copy ctor\n"; }
    Simple& operator=(const Simple&) {
        std::cout << "copy assignment\n";
        return *this;
    }
    ~Simple() { std::cout << "destructor\n"; }
};

int main() {
    Simple a;      // default ctor
    Simple b = a;  // copy ctor
    b = a;         // copy assignment
}
```

为什么这与 move 有关？因为 move 语义本质上是在复制语义不足以高效处理资源时，引入的新分支。

---

### 2. 为什么默认复制有时不够：浅拷贝问题

CS106L 用自制 `vector` 说明：如果类内部管理堆内存，默认 copy constructor 只是逐成员复制，复制的只是指针值，而不是指针所指向的资源。

```cpp
#include <algorithm>

class IntArray {
public:
    IntArray(size_t n) : size_(n), data_(new int[n]) {}

    ~IntArray() {
        delete[] data_;
    }

private:
    size_t size_;
    int* data_;
};
```

如果直接使用编译器生成的 copy constructor：

- 两个对象会指向同一块 `data_`；
- 一个析构后，另一个变悬垂指针；
- 最终可能 double free。

这就是为什么要自定义 copy constructor / copy assignment / destructor，也就是经典 **Rule of Three** 的来源。

易错点：

- 以为“成员都能复制”就说明类也能安全复制；
- 管理资源却没定义合适的拷贝控制。

---

### 3. lvalue 与 rvalue：move 的判定基础

CS106L 把 move 建立在 lvalue / rvalue 区分之上。

- **lvalue**：有持久身份、可取地址、通常有名字；
- **rvalue**：临时值、即将消失的值。

```cpp
int x = 5;   // x 是 lvalue
int y = x;   // x 可出现在 = 右边
x = 10;      // x 可出现在 = 左边

int z = 3 + 4; // 3 + 4 的结果是 rvalue
```

CS106L 给出一种直观记忆：**lvalue 有“地址身份”，rvalue 更像“临时结果”**。

为什么重要？因为对于临时对象，既然马上要销毁，就没必要深拷贝它的资源，我们可以“偷走”它的资源。

易错点：

- 把“在等号左边”当成 lvalue 的唯一标准；
- 忽略“表达式类别”与“变量名字”之间的区别。

---

### 4. rvalue reference：`T&&`

为了区分“拷贝已有稳定对象”和“接管临时对象资源”，C++11 引入了 **rvalue reference**。

```cpp
#include <iostream>

void process(int& x) {
    std::cout << "lvalue ref\n";
}

void process(int&& x) {
    std::cout << "rvalue ref\n";
}

int main() {
    int a = 10;
    process(a);   // lvalue ref
    process(20);  // rvalue ref
}
```

这就允许函数重载根据值类别做不同处理。

底层原理：

- `T&` 绑定稳定对象；
- `T&&` 绑定临时对象；
- move constructor / move assignment 就是利用这个区别。

易错点：

- 以为 `&&` 就一定代表“会自动移动”；
- 忘记“有名字的 rvalue reference 变量本身仍是 lvalue”。

---

### 5. move constructor：偷资源而不是复制资源

CS106L 给出的核心思想是：如果参数是临时对象，我们可以直接接管其内部资源，然后把源对象置于“有效但空”的状态。

```cpp
#include <algorithm>
#include <iostream>

class IntArray {
public:
    IntArray(size_t n) : size_(n), data_(new int[n]) {}

    // copy constructor
    IntArray(const IntArray& other)
        : size_(other.size_), data_(new int[other.size_]) {
        std::copy(other.data_, other.data_ + size_, data_);
    }

    // move constructor
    IntArray(IntArray&& other) noexcept
        : size_(other.size_), data_(other.data_) {
        other.size_ = 0;
        other.data_ = nullptr;
    }

    ~IntArray() {
        delete[] data_;
    }

private:
    size_t size_;
    int* data_;
};
```

代码解析：

- copy constructor：重新分配内存并逐元素复制；
- move constructor：直接拿走 `other.data_`；
- 再把 `other.data_` 置空，避免析构时 double free。

易错点：

- move 后不清空源对象，导致双重释放；
- 认为 move 后源对象“彻底不可用”。标准要求通常是“valid but unspecified state”。

---

### 6. `std::move`：它不移动，它只是强制转成 rvalue

CS106L 明确说：**`std::move` does not move anything**。它只是一个 cast，把表达式转成右值引用语义，让后续的重载解析选择 move 版本。

```cpp
#include <iostream>
#include <string>

int main() {
    std::string s = "hello";
    std::string t = std::move(s); // 允许调用 string 的 move constructor

    std::cout << t << std::endl;
}
```

底层原理：

- `s` 本身是有名字的变量，因此是 lvalue；
- `std::move(s)` 把它显式转换成可绑定到 `T&&` 的形式；
- 真正“移动资源”的是目标类型的 move constructor / move assignment。

易错点：

- 以为写了 `std::move` 就一定高效；如果类型没有 move 语义，可能仍发生拷贝；
- move 之后继续依赖源对象原值。

---

### 7. move assignment：给已有对象接管资源

如果目标对象已经存在，就不是构造，而是赋值。

```cpp
class IntArray {
public:
    ...

    IntArray& operator=(IntArray&& other) noexcept {
        if (this == &other) return *this;

        delete[] data_;          // 先释放自己原有资源

        size_ = other.size_;
        data_ = other.data_;

        other.size_ = 0;
        other.data_ = nullptr;
        return *this;
    }
};
```

代码解析：

- 先处理自移动；
- 释放左侧对象原有资源；
- 接管右侧资源；
- 清空源对象。

易错点：

- 忘记先释放旧资源，导致泄漏；
- 忘记自赋值/自移动防御；
- move assignment 不返回 `*this`。

---

### 8. Rule of Three / Five / Zero

CS106L 重点讲了 Rule of Three，也为 move 时代的 Rule of Five 做铺垫。

- **Rule of Three**：如果你显式定义了 copy constructor、copy assignment、destructor 之一，通常应考虑三者都定义；
- **Rule of Five**：进入 C++11 后，若类涉及资源管理，还应考虑 move constructor、move assignment；
- **Rule of Zero**：如果成员本身都能正确管理资源（如 `vector`、`string`、智能指针），那你最好一个都别手写。

这是现代 C++ 的重要价值观：**优先让资源管理交给标准库成员，而不是自己手写裸资源类。**

---

## 模块二：深度拓展

### 1. 工程中的应用场景

#### 容器扩容与元素迁移

`vector` 扩容时，若元素类型支持 move constructor，就可以更便宜地搬迁元素，而不是深拷贝。

#### 返回大对象

函数返回 `std::vector<std::string>`、`std::string` 等大对象时，move semantics 与 copy elision 结合，让“按值返回”变得可接受甚至推荐。

#### 资源句柄类型

如文件句柄封装类、socket 包装类、线程句柄、独占锁对象等，天然适合“可移动、不可复制”的语义。

---

### 2. C++ 标准演进

- **C++11**：rvalue references、move semantics、`std::move`、`noexcept` 成为核心；
- **C++14**：整体机制稳定；
- **C++17**：guaranteed copy elision 让很多返回值场景甚至不需要实际 move；
- **C++20**：ranges、concepts 等让可移动性进一步进入泛型约束体系。

理解这一演进的关键是：move semantics 不是为了“炫技”，而是为了解决“资源对象在值语义世界里的高效转移”问题。

---

### 3. 与 Python / Java 的对比理解

#### 对比 Python

- Python 变量绑定对象引用，赋值通常不复制底层对象，因此“move 语义”不显式出现；
- C++ 值语义更强，复制语义更明确，所以需要 move 作为补充。

#### 对比 Java

- Java 赋值大多复制引用，不复制对象；
- C++ 赋值/拷贝可能真的复制资源，因此 move 语义能显著影响性能与所有权表达；
- Java 没有与 C++ `std::move` 完全对应的机制。

---

## 模块三：课程融合注记

### 1. STL 如何对应 SJTU 数据结构手写实现

SJTU 数据结构中你手写 vector/链表/堆时，若元素或内部数组涉及动态内存，实际上已经隐含遇到了“复制时如何处理资源”的问题。CS106L 把这个问题系统化为 special member functions + move semantics。

### 2. 现代特性如何让 CS106B 算法写法更简洁

CS106B 中很多函数会返回大容器或临时结果。掌握 move/copy elision 后，你会更敢于写“值返回”的清晰接口，而不是过度依赖输出参数或裸指针，代码更现代也更安全。

### 3. 模板 / 泛型如何扩展 SJTU OOP 思维

泛型容器若想成为“真正工程可用”的类，不能只会模板化元素类型，还必须处理好 copy / move / ownership 语义。HashMap assignment 之所以难，不只是模板难，而是模板 + 迭代器 + 资源管理一起难。

---

## 模块四：检测题目

### 1. 概念辨析题

`std::move(x)` 是否真的把 `x` 的资源移动走了？

<details><summary>参考答案</summary>

不直接移动。`std::move(x)` 只是把 `x` 转换成右值引用形式，使后续重载解析有机会调用 move constructor / move assignment。真正执行资源转移的是目标类型的移动操作。

</details>

### 2. 手写代码题

为一个管理 `int* data_` 的类写出 move constructor 的核心逻辑。

<details><summary>参考答案</summary>

```cpp
MyType(MyType&& other) noexcept
    : size_(other.size_), data_(other.data_) {
    other.size_ = 0;
    other.data_ = nullptr;
}
```

核心是“偷走资源 + 把源对象置空”。

</details>

### 3. 复杂度分析题

若一个类内部管理长度为 `n` 的动态数组，则 copy constructor 与 move constructor 的时间复杂度通常分别是多少？

<details><summary>参考答案</summary>

copy constructor 通常需要重新分配并复制 `n` 个元素，复杂度 O(n)；move constructor 只转移指针和少量元信息，通常是 O(1)。

</details>

### 4. 输出预测题

下面程序会调用哪个重载？

```cpp
#include <iostream>
using namespace std;

void f(int&) { cout << "L\n"; }
void f(int&&) { cout << "R\n"; }

int main() {
    int x = 10;
    f(x);
    f(20);
}
```

<details><summary>参考答案</summary>

输出：

```cpp
L
R
```

`x` 是 lvalue，`20` 是 rvalue。

</details>

### 5. 综合应用题

为什么默认编译器生成的 copy constructor 对含裸指针成员的资源类往往不够？

<details><summary>参考答案</summary>

因为默认复制通常只是逐成员复制，裸指针成员只会复制地址，不会复制指向的堆资源。这样多个对象共享同一块资源，容易造成悬垂指针、双重释放和浅拷贝问题。

</details>

### 6. 易错陷阱题

为什么“有名字的 `T&& param`”在函数体内仍然是 lvalue？

<details><summary>参考答案</summary>

因为表达式类别由“是否具名”等语义决定，而不是变量声明里是否写了 `&&`。一旦它有名字，使用 `param` 这个表达式时就是 lvalue，因此若要继续触发移动，常需显式 `std::move(param)`。

</details>

### 7. 易错陷阱题

move 之后的对象是否一定不能再使用？

<details><summary>参考答案</summary>

不是。标准通常只保证 moved-from 对象处于“valid but unspecified state”，即仍可析构、可赋新值、通常也可调用某些无前提操作，但其具体值不应再被依赖。

</details>
