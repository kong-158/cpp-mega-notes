# 05 Templates & Generic Programming：函数模板、类模板、实例化与 concept lifting

> 参考覆盖：CS106L `WL7_Templates`、`WL10_Temp_classes`，并结合 HashMap assignment 中对 `value_type`、`iterator`、模板类文件组织的实践。  
> 本节核心：模板不是“少写几遍代码”，而是把**算法、数据结构、接口能力**从具体类型中解耦。

---

## 模块一：正文讲解

### 1. 为什么需要模板

如果我们要写一个“取最小值”的函数，针对 `int`、`double`、`std::string` 各写一遍，逻辑几乎相同，只是类型不同。模板要解决的问题正是：**当算法结构相同，只是类型不同，能否把“类型”本身参数化？**

定义上，模板是编译期的代码生成规则。它本身不是具体函数/类，而是一个“生成具体函数/类的配方”。

```cpp
#include <iostream>
#include <string>

template <typename T>
T my_min(const T& a, const T& b) {
    return a < b ? a : b;
}

int main() {
    std::cout << my_min(3, 5) << std::endl;                    // T = int
    std::cout << my_min(2.5, 1.8) << std::endl;                // T = double
    std::cout << my_min(std::string("Anna"), std::string("Bob")) << std::endl;
}
```

代码解析：

- `template <typename T>` 声明类型参数 `T`；
- 编译器根据调用点推导 `T` 并实例化具体函数；
- 所以前三次调用分别生成不同版本。

底层原理：模板实例化发生在**编译期**，不是运行时动态分派。

易错点：

- 把模板当成运行时多态；
- 误以为模板函数一定只生成一份机器码。

---

### 2. 显式实例化与隐式推导

CS106L 讲义明确区分两种调用方式：

#### 显式指定模板参数

```cpp
my_min<std::string>("Nikhil", "Ethan");
```

#### 让编译器自动推导

```cpp
my_min(3, 4); // T 自动推导为 int
```

但类型推导不是“读心术”。例如：

```cpp
my_min("Nikhil", "Ethan");
```

这里若不小心，`T` 推导可能是 `const char*`，比较的是地址，不是字典序。

易错点：

- 把 C-style string 当 `std::string` 用；
- 混合类型调用时，期待编译器自动做你心里想的转换。

---

### 3. 多模板参数与 `auto` 返回类型

CS106L 进一步指出，若两个参数类型不同，单一 `T` 就不够了。此时可以使用多个模板参数。

```cpp
#include <iostream>

template <typename T, typename U>
auto my_min2(const T& a, const U& b) {
    return a < b ? a : b;
}

int main() {
    std::cout << my_min2(4, 3.2) << std::endl; // 返回 double 语义更自然
}
```

代码解析：

- `T` 与 `U` 可以不同；
- 返回类型交给 `auto` 推导，避免手写复杂类型。

底层原理：模板参数越多，泛化能力越强，但对运算符与返回类型规则要求也更明确。

易错点：

- 混合类型时仍写单模板参数，导致窄化或错误推导；
- 返回引用/值类型没有想清楚，产生悬垂或多余拷贝。

---

### 4. concept lifting：把问题一步步泛化

这是 CS106L 非常有 Stanford 风格的一点。不是只教你“模板怎么写”，而是教你怎么问：**我当前的函数做了哪些不必要的假设？**

最初版本可能是：

```cpp
int count_occurrences(const std::vector<int>& vec, int val) {
    int count = 0;
    for (size_t i = 0; i < vec.size(); ++i) {
        if (vec[i] == val) count++;
    }
    return count;
}
```

先去掉“必须是 int”：

```cpp
template <typename T>
int count_occurrences(const std::vector<T>& vec, const T& val) {
    int count = 0;
    for (size_t i = 0; i < vec.size(); ++i) {
        if (vec[i] == val) count++;
    }
    return count;
}
```

再去掉“必须是 vector，必须能下标访问”：

```cpp
template <typename InputIt, typename T>
int count_occurrences(InputIt begin, InputIt end, const T& val) {
    int count = 0;
    for (auto it = begin; it != end; ++it) {
        if (*it == val) count++;
    }
    return count;
}
```

代码解析：

- 函数不再关心容器类型；
- 只要求输入区间能遍历、能解引用、元素能与 `val` 比较。

这就从“一个具体函数”提升成“一个泛型算法”。

易错点：

- 泛化时仍偷偷依赖 `size()`、`[]` 等容器特性；
- 忘记模板真正依赖的是“操作能力”，而不是某个类名。

---

### 5. 类模板：泛型数据结构

CS106L 的 template classes 直接对应 STL 容器思想。类模板允许把“元素类型”参数化，让一份数据结构代码服务多种类型。

```cpp
#include <iostream>

template <typename T>
class Box {
public:
    Box(const T& value) : value_(value) {}

    const T& get() const {
        return value_;
    }

private:
    T value_;
};

int main() {
    Box<int> a(10);
    Box<std::string> b("hello");

    std::cout << a.get() << std::endl;
    std::cout << b.get() << std::endl;
}
```

底层原理：

- `Box` 本身不是完整类型；
- `Box<int>`、`Box<std::string>` 才是具体类型；
- 编译器会为不同实例生成对应代码。

易错点：

- 把 `Box` 当作可直接定义对象的类型；
- 类外定义成员函数时漏写模板头与 `Box<T>::`。

---

### 6. 模板类的文件组织

CS106L `WL10_Temp_classes` 专门讲了为什么模板类实现通常不能像普通类那样“只放在 cpp 里”。原因在于：**模板只有在实例化时才生成代码，而实例化点往往在使用它的翻译单元。**

因此常见做法有两种：

1. 直接把实现写在头文件；
2. 在 `.h` 末尾 `#include "xxx.cpp"` / `xxx.tpp`。

HashMap assignment 采用的就是第二种组织：在 `hashmap.h` 末尾包含 `hashmap.cpp`。

易错点：

- 按普通类习惯把模板实现全丢进独立 cpp，结果链接失败；
- 不理解“模板是按需实例化”的编译模型。

---

### 7. member types：`value_type`、`iterator`

HashMap assignment 里非常强调 type alias：

```cpp
using value_type = std::pair<const K, M>;
using iterator = HashMapIterator<HashMap, false>;
using const_iterator = HashMapIterator<HashMap, true>;
```

这体现了模板类的一个重要工程点：**把依赖模板参数的内部类型，对外暴露为标准别名。**

例如 STL 容器都有：

- `value_type`
- `iterator`
- `const_iterator`

这样算法、适配器、用户代码都能统一书写。

在类外定义依赖类型时，还会遇到 `typename`：

```cpp
template <typename T>
typename MyVector<T>::iterator MyVector<T>::begin() {
    ...
}
```

原因：编译器需要你显式说明 `MyVector<T>::iterator` 是类型，而不是静态成员。

易错点：

- 在依赖名之前漏写 `typename`；
- 忘记 `value_type` 不一定等于模板参数本身，例如 `map<K, V>` 的 value_type 是 pair。

---

## 模块二：深度拓展

### 1. 工程中的应用场景

#### 泛型算法库

STL 算法是模板函数的典范：一份 `sort/find/count_if` 服务无数容器类型。

#### 通用容器 / 基础设施组件

像 `vector<T>`、`optional<T>`、`unique_ptr<T>`、`function<R(Args...)>`，本质上都依赖模板把“承载的值类型”参数化。

#### 零开销抽象

模板的优势在于：抽象发生在编译期，通常不会像虚函数那样带来固定运行时派发成本。这也是 C++ 泛型能在高性能场景广泛使用的核心原因。

---

### 2. C++ 标准演进

- **C++11**：`auto`、右值引用、可变参数模板、类型萃取工具成熟，模板能力大幅增强；
- **C++14**：泛型 lambda、返回类型推导更自然；
- **C++17**：`if constexpr`、折叠表达式，让模板元编程更易读；
- **C++20**：concepts 正式加入，把“模板对类型有哪些隐含要求”转变为可显式声明的约束。

CS106L 虽然主要停留在前 concepts 时代的写法，但 concept lifting 的思想，本质上正是在为 C++20 concepts 做认知铺垫。

---

### 3. 与 Python / Java 的对比理解

#### 对比 Python

- Python 是鸭子类型：能用就行，错误常延迟到运行时；
- C++ 模板是静态鸭子类型：也关心“能不能做这些操作”，但在编译期检查；
- 因而模板报错复杂，但性能高、类型安全强。

#### 对比 Java

- Java generics 主要是类型检查层面的泛型，很多信息在运行时被擦除（type erasure）；
- C++ 模板会真正实例化生成不同代码；
- 因此 C++ 模板更强，但编译与错误信息也更复杂。

---

## 模块三：课程融合注记

### 1. CS106L 的模板如何对应 SJTU 数据结构手写实现

SJTU 数据结构里你手写顺序表、链表、堆、哈希表时，元素类型往往默认写死成 `int`。CS106L 的模板会逼你思考：这些结构真正依赖的是“元素要支持哪些操作”，而不是“元素必须是 int”。这让数据结构从练习题升级为通用库组件。

### 2. 现代特性如何让 CS106B 算法写法更简洁

CS106B 的很多算法函数都可以进一步泛化为模板函数。例如图遍历里“输出路径”“统计满足条件的节点数”，都可以抽象成接受 iterator 或 predicate 的模板逻辑，减少重复代码。

### 3. 模板 / 泛型如何扩展 SJTU 程设的 OOP 思维

传统 OOP 强调“为一类对象定义接口”；模板进一步强调“让接口和算法脱离具体类型”。因此模板并不是 OOP 的对立面，而是把复用从“继承层次”扩展到“类型参数化”的另一条路。

---

## 模块四：检测题目

### 1. 概念辨析题

模板函数是在运行时根据参数类型动态生成的吗？

<details><summary>参考答案</summary>

不是。模板实例化发生在编译期。编译器在看到具体调用时，推导模板参数并生成对应的具体函数/类代码。

</details>

### 2. 手写代码题

写一个函数模板 `my_swap`，交换两个同类型变量。

<details><summary>参考答案</summary>

```cpp
template <typename T>
void my_swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}
```

</details>

### 3. 复杂度分析题

模板是否会改变原算法的渐进时间复杂度？例如一个模板函数内部只有一次长度为 `n` 的循环，其复杂度是什么？

<details><summary>参考答案</summary>

模板本身不会改变算法的渐进复杂度。若函数内部只有一次长度为 `n` 的线性循环，则复杂度仍是 O(n)。模板影响的是复用方式和编译期实例化，而不是算法本质复杂度。

</details>

### 4. 输出预测题

下面程序输出什么？

```cpp
#include <iostream>
using namespace std;

template <typename T>
T my_min(T a, T b) {
    return a < b ? a : b;
}

int main() {
    cout << my_min(8, 3) << endl;
}
```

<details><summary>参考答案</summary>

输出：

```cpp
3
```

模板参数 `T` 被推导为 `int`。

</details>

### 5. 综合应用题

解释为什么下面这版“泛型计数函数”还不够泛型：

```cpp
template <typename Collection, typename T>
int count_occurrences(const Collection& c, const T& val) {
    int count = 0;
    for (size_t i = 0; i < c.size(); ++i) {
        if (c[i] == val) count++;
    }
    return count;
}
```

<details><summary>参考答案</summary>

因为它仍然假设集合支持 `size()` 和 `operator[]`。像 `set`、`list`、输入流区间都不满足这些条件。更泛型的做法是改成接收迭代器区间 `[begin, end)`。

</details>

### 6. 易错陷阱题

为什么 `my_min("Anna", "Bob")` 可能不是按字典序比较？

<details><summary>参考答案</summary>

因为字符串字面量会推导成 `const char*`，模板实例化后比较的是指针地址而不是字符串内容。应显式转成 `std::string`，或者显式指定模板参数为 `std::string`。

</details>

### 7. 易错陷阱题

为什么模板类成员函数实现通常要放在头文件，或被头文件包含？

<details><summary>参考答案</summary>

因为模板只有在实例化时才生成代码，而实例化常发生在使用它的翻译单元。如果实现只放在独立 cpp 中，其他文件在实例化时看不到定义，就会导致链接或编译问题。

</details>
