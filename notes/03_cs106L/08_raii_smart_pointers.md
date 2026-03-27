# 08 RAII & Smart Pointers：资源管理、异常安全与现代所有权模型

> 参考覆盖：CS106L `WL15_RAII`，并与前一讲 move semantics、special member functions 形成闭环。  
> 本节核心：RAII 不是“智能指针专属技巧”，而是现代 C++ 管理资源的总原则；智能指针只是把 RAII 应用于 heap memory 的标准工具。

---

## 模块一：正文讲解

### 1. 为什么资源管理不能靠手写 `delete` / `close`

CS106L 用一个看似简单的函数说明：程序路径远比你肉眼看到的多。只要有函数调用、对象构造、字符串拼接、运算符重载，就可能出现异常路径。一旦资源释放写在函数末尾，异常就会让释放逻辑被跳过。

```cpp
std::string evaluate_name(int id) {
    Person* p = new Person(id);

    auto result = p->first() + " " + p->last();

    delete p;
    return result;
}
```

若 `p->first()` 或字符串拼接抛异常，`delete p` 就执行不到，发生内存泄漏。

同理：

- 文件需要 `close()`；
- 锁需要 `unlock()`；
- socket 需要 `close()`；
- 堆内存需要 `delete`。

所以问题不是“你会不会手写释放”，而是**你能不能保证所有路径都释放**。

---

### 2. RAII 的定义与核心思想

RAII = **Resource Acquisition Is Initialization**。

定义上：

- 资源应在对象构造时获得；
- 资源应在对象析构时释放。

这样设计的好处：

1. 对象一旦构造成功，就处于有效状态；
2. 析构函数会在离开作用域时自动调用，即使有异常也通常会执行栈展开；
3. 调用者不必手动记忆何时释放资源。

这意味着：**把资源绑定到对象生命周期上，而不是绑定到程序员记忆力上。**

---

### 3. RAII 与文件流：最经典案例

CS106L 直接指出，下面这种旧式写法不是 RAII-compliant：

```cpp
void printFile() {
    std::ifstream input;
    input.open("hamlet.txt");

    std::string line;
    while (std::getline(input, line)) {
        std::cout << line << std::endl;
    }

    input.close();
}
```

现代写法应是：

```cpp
#include <fstream>
#include <iostream>
#include <string>

void printFile() {
    // 构造时打开文件
    std::ifstream input("hamlet.txt");

    std::string line;
    while (std::getline(input, line)) {
        std::cout << line << std::endl;
    }

    // 析构时自动关闭文件
}
```

代码解析：

- `input` 是对象，不是裸句柄；
- 文件资源由 `ifstream` 接管；
- 函数离开作用域时，无论正常返回还是异常，析构都会尝试释放文件资源。

易错点：

- 还停留在“必须手动 close 才专业”的误解；
- 打开失败不检查流状态。

---

### 4. RAII 与锁：`lock_guard`

锁比内存泄漏更危险，因为忘记释放可能导致死锁。CS106L 用 `lock_guard` 说明：RAII 适用于一切资源，不只是内存。

错误风格：

```cpp
void cleanDatabase(std::mutex& databaseLock, std::map<int, int>& database) {
    databaseLock.lock();

    // 中间若抛异常，unlock 不会执行
    database[1] = 42;

    databaseLock.unlock();
}
```

正确风格：

```cpp
#include <map>
#include <mutex>

void cleanDatabase(std::mutex& databaseLock, std::map<int, int>& database) {
    std::lock_guard<std::mutex> lock(databaseLock);

    // 自动持有锁
    database[1] = 42;

    // 作用域结束时自动解锁
}
```

底层原理：

- `lock_guard` 构造时 `lock()`；
- 析构时 `unlock()`；
- 用户不直接管理释放时机。

易错点：

- 觉得多包一层对象“麻烦”，但实际上这正是异常安全的关键；
- 写成匿名临时对象导致立刻析构，锁马上释放。

---

### 5. raw pointer 为什么不是 RAII

裸指针只是一个地址值，本身不代表所有权，也不会在生命周期结束时自动释放所指资源。

```cpp
void rawPtrFn() {
    int* p = new int(42);

    // 若中间抛异常，delete 不会执行
    delete p;
}
```

从 CS106L 视角看，问题不在于“raw pointer 语法丑”，而在于它**没有把资源释放和作用域绑定在一起**。

这就是为什么现代 C++ 强调：若表示拥有关系，优先使用智能指针或直接使用值成员容器。

---

### 6. `std::unique_ptr`：独占所有权

`unique_ptr` 是最重要、最常用的智能指针。它表示：**同一时刻只有一个所有者拥有这块资源。**

```cpp
#include <iostream>
#include <memory>

int main() {
    std::unique_ptr<int> p = std::make_unique<int>(42);

    std::cout << *p << std::endl;

    // 离开作用域自动 delete
}
```

底层原理：

- `unique_ptr` 内部保存裸指针；
- 析构时自动调用 deleter（默认 `delete`）；
- 禁止复制，避免多个对象同时认为自己独占同一资源；
- 支持移动，所有权可转移。

```cpp
std::unique_ptr<int> p1 = std::make_unique<int>(10);
std::unique_ptr<int> p2 = std::move(p1); // 所有权转移
```

转移后：

- `p2` 拥有资源；
- `p1` 通常变为空。

易错点：

- 试图复制 `unique_ptr`；
- move 后继续假设原指针仍有效；
- 手动 `delete p.get()`，导致双重释放风险。

---

### 7. `std::shared_ptr` 与 `std::weak_ptr`

如果确实需要多个所有者共享同一对象，就用 `shared_ptr`。它采用引用计数：当最后一个 `shared_ptr` 离开作用域时，对象才真正销毁。

```cpp
#include <iostream>
#include <memory>

int main() {
    std::shared_ptr<int> p1 = std::make_shared<int>(100);

    {
        std::shared_ptr<int> p2 = p1; // 引用计数 +1
        std::cout << *p2 << std::endl;
    } // p2 销毁，计数 -1

    std::cout << *p1 << std::endl;
} // 最后计数归零，资源释放
```

`weak_ptr` 则是不参与所有权计数的观察者，用来打破循环引用。

```cpp
std::shared_ptr<int> sp = std::make_shared<int>(5);
std::weak_ptr<int> wp = sp;
```

易错点：

- 把 `shared_ptr` 当默认首选，导致所有权关系混乱；
- 不理解循环引用会让引用计数永不归零；
- 没有在访问前 `lock()` 检查 `weak_ptr` 是否仍有效。

---

### 8. 为什么总是优先 `make_unique` / `make_shared`

CS106L 明确建议：

- 总是优先 `std::make_unique<T>()`
- 通常也优先 `std::make_shared<T>()`

```cpp
auto p = std::make_unique<std::string>("hello");
auto q = std::make_shared<std::vector<int>>(10, 0);
```

好处：

- 避免手写 `new`；
- 语义更清晰；
- 更异常安全；
- 对 `shared_ptr` 还可能减少分配次数。

易错点：

- 习惯性 `unique_ptr<T> p(new T(...));`；
- 混用裸指针与智能指针所有权，导致资源归属不清。

---

## 模块二：深度拓展

### 1. 工程中的应用场景

#### `unique_ptr`

适用于：

- 树 / 图节点的独占子节点；
- pImpl 模式；
- 工厂函数返回独占资源；
- 替代手写 `new/delete`。

#### `shared_ptr`

适用于：

- 插件系统 / 对象注册表中共享对象寿命；
- 确实存在多方共同拥有关系的场景；
- 异步回调需要延长对象生命周期。

#### `weak_ptr`

适用于：

- 观察缓存对象是否仍存在；
- 打破双向关系中的循环引用，如 parent-child graph 里一侧使用 weak。

---

### 2. C++ 标准演进

- **C++11**：`unique_ptr`、`shared_ptr`、`weak_ptr` 纳入标准，RAII 内存管理成为主流；
- **C++14**：`make_unique` 加入标准；
- **C++17/20**：智能指针生态继续完善，但核心思想已成熟。

真正的趋势是：**现代 C++ 越来越鼓励显式所有权模型，而不是原始裸指针到处飞。**

---

### 3. 与 Python / Java 的对比理解

#### 对比 Python

- Python 有垃圾回收，很多资源释放更依赖引用计数/GC；
- `with open(...) as f:` 的上下文管理，与 RAII 思想高度相似；
- C++ 没有统一 GC，因此 RAII 成为核心资源管理范式。

#### 对比 Java

- Java 内存由 GC 管理，但文件、锁、socket 等非内存资源仍需显式释放；
- Java `try-with-resources` 与 C++ RAII 在思想上非常接近；
- C++ 的优势是把这一模式融入语言对象生命周期本身，而不是额外语法块。

---

## 模块三：课程融合注记

### 1. STL 如何对应 SJTU 数据结构手写实现

SJTU 数据结构里你会手写链表、树、图节点，经常 `new Node`。CS106L 的 RAII 视角会追问：这些节点由谁释放？何时释放？异常时怎么办？如果你把“结构实现”与“所有权模型”结合起来看，数据结构代码才真正工程化。

### 2. 现代特性如何让 CS106B 算法写法更简洁

CS106B 的树、图、回溯结构若用 `unique_ptr` 管理节点，可以显著减少手动清理逻辑。这样你能把更多精力放在算法正确性上，而不是析构遍历和资源回收。

### 3. 模板 / 泛型如何扩展 SJTU OOP 思维

智能指针本身就是模板类：`unique_ptr<T>`、`shared_ptr<T>`。这说明模板不仅能表示“容器承载任意元素”，也能表示“所有权包装任意资源对象”。换言之，泛型不仅服务数据结构，也服务资源管理抽象。

---

## 模块四：检测题目

### 1. 概念辨析题

什么是 RAII？为什么它比“手动在函数末尾释放资源”更可靠？

<details><summary>参考答案</summary>

RAII 指资源在对象构造时获取、在析构时释放。它把资源生命周期绑定到对象作用域，使得即使出现异常，离开作用域时析构仍会自动释放资源，因此比手动在函数末尾写 `delete/close/unlock` 更可靠。

</details>

### 2. 手写代码题

用 `std::unique_ptr<int>` 改写下面代码：

```cpp
int* p = new int(42);
// use p
delete p;
```

<details><summary>参考答案</summary>

```cpp
#include <memory>

std::unique_ptr<int> p = std::make_unique<int>(42);
// use *p
```

离开作用域自动释放，无需手写 `delete`。

</details>

### 3. 复杂度分析题

`unique_ptr` 的移动操作通常是什么时间复杂度？为什么？

<details><summary>参考答案</summary>

通常是 O(1)。因为它只需要转移内部保存的裸指针和少量状态，不需要复制底层对象本身。

</details>

### 4. 输出预测题

下面代码能否编译？为什么？

```cpp
#include <memory>
using namespace std;

int main() {
    unique_ptr<int> p1 = make_unique<int>(5);
    unique_ptr<int> p2 = p1;
}
```

<details><summary>参考答案</summary>

不能编译。`unique_ptr` 禁止复制，因为它表示独占所有权。若允许复制，就会产生两个所有者同时认为自己该在析构时释放同一块资源。

</details>

### 5. 综合应用题

为什么 `lock_guard` 是 RAII 思想的例子，而不仅仅是“一个方便的锁工具”？

<details><summary>参考答案</summary>

因为 `lock_guard` 在构造时获取锁，在析构时释放锁，把“锁资源”的生命周期绑定到对象作用域，即使异常发生也能自动解锁。这完全符合 RAII 的定义。

</details>

### 6. 易错陷阱题

为什么一般不推荐把 `shared_ptr` 当成默认智能指针？

<details><summary>参考答案</summary>

因为 `shared_ptr` 会引入共享所有权与引用计数开销，也容易让对象生命周期变得隐式复杂，甚至形成循环引用。现代 C++ 更推荐默认使用 `unique_ptr`，只有确实存在共享所有权需求时才使用 `shared_ptr`。

</details>

### 7. 易错陷阱题

为什么下面写法可能有问题？

```cpp
std::unique_ptr<int> p = std::make_unique<int>(10);
int* raw = p.get();
delete raw;
```

<details><summary>参考答案</summary>

`p` 仍然认为自己拥有这块内存，析构时还会再次 `delete`，从而导致 double free。`get()` 返回裸指针仅用于观察或临时非拥有访问，不能手动释放其资源。

</details>
