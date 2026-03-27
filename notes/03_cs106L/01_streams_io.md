# 01 Streams & I/O：流、文件、字符串流与状态控制

> 参考覆盖：CS106L `WL4_Streams`，并结合课程 README 中的 Streams / File Streams / String Streams / Buffering / State Bits / Chaining 主线整理。  
> 语言规范：正文与解析使用中文，代码与术语保留英文。

---

## 模块一：正文讲解

### 1. 什么是 stream

在 CS106L 里，**stream** 被定义为“输入输出的抽象”。它的核心思想是：不管数据来自控制台、文件、字符串缓存，还是输出到终端、文件、内存，本质上都可以统一看成“一串字符序列”的流动过程。程序真正要做的，是在**对象表示**与**字符串表示**之间来回转换。

这和 SJTU 程序设计里把输入输出仅仅看成 `cin/cout` 的用法不同。CS106L 更强调：`std::cin`、`std::cout`、`std::ifstream`、`std::ofstream`、`std::istringstream`、`std::ostringstream` 只是不同来源与去向的流对象，它们共享大量一致接口，因此代码能复用。

从底层原理看，stream 可以理解为一个带状态的对象，内部维护：

- 一个**buffer**，用于暂存尚未读取或尚未写出的字符；
- 一组**state bits**，用于描述当前是否还能继续读写；
- 一套重载的 `operator>>` / `operator<<`，负责把类型转换为字符序列，或把字符序列解析成类型。

也就是说，流不是语法糖，而是一套类型系统 + 状态机 + 缓冲机制。

先看最基本的输出流：

```cpp
#include <iostream>
#include <string>

int main() {
    std::string name = "Stanford";
    int year = 2021;
    double score = 95.5;

    // 向标准输出流写入字符串
    std::cout << "Course: " << name << std::endl;

    // 向标准输出流写入整数
    std::cout << "Year: " << year << std::endl;

    // 向标准输出流写入浮点数
    std::cout << "Score: " << score << std::endl;

    // 混合拼接输出，不同类型会自动选择合适的 operator<<
    std::cout << "Summary -> " << name << ", " << year << ", " << score << std::endl;

    return 0;
}
```

代码解析：

- `std::cout` 的类型是 `std::ostream`；
- `<<` 不是特殊语法，本质上是函数调用；
- 每次插入数据时，流会把数据转成字符写入 buffer；
- `std::endl` 不仅换行，还会主动 flush buffer。

易错点：

- 把 `std::endl` 当成单纯的换行符。实际上它还会 flush，频繁使用可能降低性能；
- 误以为任意自定义类型都能直接 `cout << obj`。如果没有重载 `operator<<`，编译会失败。

---

### 2. 输出流 `ostream` 与输入流 `istream`

**输出流**负责把程序中的数据写到外部；**输入流**负责把外部字符解析成程序中的对象。CS106L 强调二者都遵循统一抽象。

#### 输出流示例

```cpp
#include <fstream>
#include <iostream>

int main() {
    // 创建文件输出流，打开 out.txt
    std::ofstream out("out.txt");

    // 向文件中写入内容
    out << 42 << std::endl;
    out << "hello file" << std::endl;

    // 文件流离开作用域时会自动关闭
    return 0;
}
```

#### 输入流示例

```cpp
#include <iostream>
#include <string>

int main() {
    int x;
    std::string word;

    // 从标准输入依次读取整数和字符串
    std::cin >> x >> word;

    std::cout << "x = " << x << std::endl;
    std::cout << "word = " << word << std::endl;
    return 0;
}
```

底层原理：

- `operator>>` 会尝试从输入缓冲区读取字符；
- 会根据目标变量类型决定解析规则；
- 对 `int`，它通常会跳过前导空白，再尽可能多读数字；
- 对 `std::string`，默认读到下一个空白字符为止。

例如输入：

```text
42 abcd
```

执行 `std::cin >> x >> word;` 后：

- `x == 42`
- `word == "abcd"`

易错点：

- 认为 `>>` 读取 string 时会读整行，实际上只读一个“word”；
- 读取失败后不检查流状态，导致后续逻辑继续使用脏数据。

---

### 3. 文件流 `ifstream` / `ofstream`

文件流是把“文件”包装成 stream 对象，使文件 I/O 与控制台 I/O 用统一接口完成。这也是 RAII 思想的早期体现：**打开文件的动作放在构造阶段，关闭文件由析构自动完成**。

```cpp
#include <fstream>
#include <iostream>
#include <string>

int main() {
    // 以输入模式打开文件
    std::ifstream input("data.txt");

    // 检查文件是否成功打开
    if (!input) {
        std::cout << "Failed to open file." << std::endl;
        return 1;
    }

    std::string line;

    // 按行读取
    while (std::getline(input, line)) {
        std::cout << "Read line: " << line << std::endl;
    }

    // 无需手动 close，析构时会自动关闭
    return 0;
}
```

代码解析：

- `std::ifstream input("data.txt");` 在构造时尝试打开文件；
- `if (!input)` 本质是在判断流对象能否转换成 `bool`；
- `std::getline` 按行读取，适合有空格的文本；
- 读到 EOF 时，fail/eof 状态会被置位，循环结束。

易错点：

- 打开文件后不检查是否成功；
- 使用 `while (!input.eof())` 作为循环条件，这是经典错误；
- 忘记 Windows/UTF-8 编码问题对中文文本的影响。

正确读循环应写成：

```cpp
while (std::getline(input, line)) {
    // 只有本次读成功才进入循环体
}
```

而不是：

```cpp
while (!input.eof()) {
    std::getline(input, line); // 可能最后一次已经失败
}
```

---

### 4. 字符串流 `stringstream`

`stringstream` 是 CS106L 非常强调的工具，因为它把“字符串”当成流，从而让字符串解析和格式化变成和文件 I/O 一样的过程。

#### `istringstream`：从字符串读

```cpp
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::string input = "5 seventy 2";
    std::istringstream iss(input);

    int x, z;
    std::string y;

    iss >> x >> y >> z;

    std::cout << x << std::endl; // 5
    std::cout << y << std::endl; // seventy
    std::cout << z << std::endl; // 2
    return 0;
}
```

#### `ostringstream`：向字符串写

```cpp
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::ostringstream oss;

    oss << "name=" << "alice" << ", score=" << 98;

    std::string result = oss.str();
    std::cout << result << std::endl;
    return 0;
}
```

底层原理：

- `istringstream` 内部以字符串 buffer 作为输入源；
- `ostringstream` 内部以字符串 buffer 作为输出目标；
- 这使得解析 CSV、日志、命令参数、配置项都非常自然。

易错点：

- 多次复用同一个 stringstream 时忘记 `clear()` 和重置底层字符串；
- 误以为 `stringstream` 比手写拼接一定更快，实际上它更偏重可读性与格式化便利。

---

### 5. `>>` 与 `getline` 的差异

这是几乎所有初学者都会踩的坑，也是 CS106L slides 明确提醒“Don’t mix `>>` with `getline`”的地方。

- `operator>>`：读取到下一个空白为止，但**不会消费后续整行内容以外的语义边界**；
- `getline`：读取到分隔符（默认 `\n`）为止，并**会把分隔符也消耗掉**。

看一个经典错误：

```cpp
#include <iostream>
#include <string>

int main() {
    int age;
    std::string name;

    std::cin >> age;
    std::getline(std::cin, name);

    std::cout << "age = " << age << std::endl;
    std::cout << "name = " << name << std::endl;
    return 0;
}
```

若输入：

```text
20
Alice
```

则 `getline` 很可能读到的是上一行残留的空行。

原因：

- `std::cin >> age` 读取 `20` 后，换行符 `\n` 仍留在缓冲区；
- 紧接着 `getline` 看到的第一个字符就是 `\n`，于是读到空串。

修正方式：

```cpp
#include <iostream>
#include <limits>
#include <string>

int main() {
    int age;
    std::string name;

    std::cin >> age;

    // 忽略当前行剩余内容，尤其是换行符
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::getline(std::cin, name);

    std::cout << "age = " << age << std::endl;
    std::cout << "name = " << name << std::endl;
    return 0;
}
```

易错点：

- 只写 `cin.ignore();`，在复杂输入里可能不够；
- 在循环里混用 `>>` 和 `getline` 却没有统一解析策略。

---

### 6. buffering：缓冲机制

CS106L 特别强调 **buffering**，因为 I/O 慢，不可能每输出一个字符就立即做一次系统调用。stream 通常会先把数据写入 buffer，等到合适时机再批量刷新。

```cpp
#include <iostream>

int main() {
    std::cout << "Hello";
    std::cout << " ";
    std::cout << "World";

    // 此时内容可能仍在缓冲区
    std::cout << std::flush; // 手动刷新

    return 0;
}
```

底层原理：

- buffer 减少系统调用次数；
- `std::flush`：刷新但不换行；
- `std::endl`：换行并刷新；
- `"\n"`：仅换行字符，不保证刷新。

工程上常见建议：

- 调试日志可以用 `std::cerr`，它通常是无缓冲或行缓冲；
- 性能敏感输出尽量使用 `"\n"` 代替 `std::endl`。

易错点：

- 误以为 `cout << "test";` 立刻就一定显示；
- 在交互题或在线评测中忘记 flush，导致程序“卡住”。

---

### 7. state bits：流状态位

流对象内部带有状态位，CS106L 重点提到四类：

- `goodbit`：状态正常；
- `failbit`：最近一次格式化读写失败；
- `eofbit`：到达文件末尾；
- `badbit`：底层设备或系统级错误。

这就是为什么流可以直接放在条件判断里。

```cpp
#include <iostream>
#include <sstream>

int main() {
    std::istringstream iss("10 20 x 30");
    int value;

    while (iss >> value) {
        // 只有提取成功才会进入
        std::cout << "Read: " << value << std::endl;
    }

    // 此时因为读到 x，流处于 fail 状态
    std::cout << "fail = " << iss.fail() << std::endl;
    return 0;
}
```

代码解析：

- 读到 `10`、`20` 时成功；
- 读到 `x` 时无法解析成 `int`，`failbit` 被置位；
- 后续再读会被冻结，除非调用 `clear()`。

恢复方式：

```cpp
iss.clear(); // 清除 fail 状态
```

如果还要重新读，还需要重置读指针，例如文件流可 `seekg(0)`。

易错点：

- 只调用 `clear()` 但不处理缓冲区中的错误字符；
- 不理解 `!stream` 检查的是状态，而不是“对象是否为空”。

---

### 8. chaining：为什么 `<< << <<` 能连写

CS106L 用它解释 operator overloading 的思想。`<<` 和 `>>` 本质上是函数，并且**返回流本身的引用**，因此可以链式调用。

```cpp
#include <iostream>

int main() {
    std::cout << "answer = " << 42 << ", pi = " << 3.14 << std::endl;
    return 0;
}
```

概念上等价于：

```cpp
operator<<(operator<<(std::cout, "answer = "), 42);
```

再继续把结果这个 `ostream&` 传给后续 `operator<<`。

这也解释了为什么自定义类型想支持输出时，往往要写：

```cpp
std::ostream& operator<<(std::ostream& out, const MyType& obj);
```

易错点：

- 返回类型写成 `void`，导致链式输出失效；
- 参数顺序写反，和标准用法不一致。

---

## 模块二：深度拓展

### 1. 实际工程中的应用场景

#### 场景一：配置文件解析

很多配置项本质上是一行字符串，需要拆成不同字段。此时 `istringstream` 很自然。

```cpp
std::string line = "timeout=30 retry=5";
std::istringstream iss(line);
std::string item;
while (iss >> item) {
    // 再按 '=' 拆分
}
```

#### 场景二：日志构造

`ostringstream` 适合把多种类型安全拼接成日志字符串，避免手写 `to_string` + `+` 的繁琐。

#### 场景三：文件导入导出

业务代码往往会把“文件流”和“解析函数”解耦：上层传入任意 `istream&`，下层只关心如何读。这正是流抽象的威力。

```cpp
void parseStudent(std::istream& in);
```

这样既能接 `std::cin`，也能接 `ifstream`，还能接 `istringstream` 做单元测试。

---

### 2. C++ 标准演进

- **C++11**：标准库流体系已经成熟，`stringstream`、文件流、状态位、RAII 风格都已稳定；
- **C++14**：I/O 核心机制变化不大，主要是语言层面让泛型与 lambda 更方便，从而更容易配合流使用；
- **C++17**：`std::filesystem` 出现，文件路径与文件处理生态更完整；结构化绑定也让 `pair` / 解析结果更易读；
- **C++20**：引入 `std::format`（并非 stream，但提供新一代格式化思路），同时 ranges 让“读取 + 转换 + 处理”的组合更现代。

要注意：**stream 是 C++ 很早就存在的基础设施，现代标准更多是在它周围补充更高级的格式化和范围处理工具，而不是替代它。**

---

### 3. 与 Python / Java 的对比理解

#### 对比 Python

- Python 的 `print()` 更像高级封装，隐藏了格式化与 flush 细节；
- Python 文件对象也有 read/write/close，但类型检查弱、运算符重载风格不明显；
- Python 的 `io.StringIO` 可以类比 `stringstream`。

理解桥梁：C++ stream 更“类型安全 + 可重载 + 可扩展”，但语法负担也更重。

#### 对比 Java

- Java 也有 `InputStream` / `OutputStream` / `Reader` / `Writer`，但字符流与字节流分得更细；
- Java 常见 `Scanner` / `BufferedReader` / `PrintWriter` 的组合，思想上和 C++ 的 stream + buffer 很接近；
- C++ 的 `operator<<` 链式写法更紧凑，但 Java 的 API 往往更显式。

---

## 模块三：课程融合注记

### 1. 与 SJTU 程序设计（C++）的关联

SJTU 程设里常把输入输出当作语法题：`cin/cout`、文件读写、格式化输出。而 CS106L 把它提升为抽象层次：**输入源和输出目的地都可以统一成流接口**。这让“函数接收 `istream&` / `ostream&` 参数”的写法变得自然，也更接近工程代码。

### 2. 与 SJTU 数据结构的关联

数据结构课里很多题会从文件读入图、树、数组，再构建结构。如果使用流抽象，可以把“读入策略”与“结构构建”分离。例如同一个建图函数既能从标准输入读，也能从文件读，还能从字符串测试数据读。这比把 `cin` 写死在函数内部更模块化。

### 3. 与 CS106B 的关联

CS106B 强调算法思维，但很多算法题本质上有大量输入解析工作。CS106L 的 `stringstream`、文件流、状态判断，能让 CS106B 的图搜索、路径题、文本处理题写得更干净。例如 WikiRacer 之类任务里，字符串解析与文件处理几乎离不开这些工具。

### 4. CS106L 的 STL 如何对应 SJTU 数据结构的手写实现

SJTU 数据结构强调手写顺序表、链表、栈、队列；CS106L 则告诉你：即使你最终调用的是 STL 容器，外部世界与容器交互时依然主要靠流来读入/输出数据。也就是说，**数据结构负责组织数据，stream 负责搬运数据**。两者在工程中是天然搭档。

---

## 模块四：检测题目

### 1. 概念辨析题

为什么说 `std::istream` 和 `std::ifstream` 能共享很多读取代码？

<details><summary>参考答案</summary>

因为 `std::ifstream` 本质上是输入流的一种，遵循 `istream` 接口。只要函数写成接收 `std::istream&`，就可以同时处理标准输入、文件输入、字符串输入等多种来源，这体现了流抽象的统一性。

</details>

### 2. 手写代码题

写一个函数 `readAllInts(std::istream& in)`，把流中的所有整数读入 `std::vector<int>` 并返回。

<details><summary>参考答案</summary>

```cpp
#include <vector>
#include <istream>

std::vector<int> readAllInts(std::istream& in) {
    std::vector<int> result;
    int x;
    while (in >> x) {
        result.push_back(x);
    }
    return result;
}
```

关键点：循环条件直接写 `in >> x`，而不是 `!in.eof()`。

</details>

### 3. 复杂度分析题

设文件中共有 `n` 个整数，使用

```cpp
while (in >> x) vec.push_back(x);
```

读入 `vector`，时间复杂度是多少？若不考虑扩容常数，如何分析？

<details><summary>参考答案</summary>

总时间复杂度是 **O(n)**。每次成功提取一个整数做一次常数级解析与 `push_back`（均摊 O(1)），循环执行 `n` 次，因此总体 O(n)。若考虑 vector 扩容，均摊复杂度仍然是 O(n)。

</details>

### 4. 输出预测题

下面程序输出什么？

```cpp
#include <iostream>
#include <sstream>
using namespace std;

int main() {
    istringstream iss("12 abc 34");
    int a, c;
    string b;
    iss >> a >> b >> c;
    cout << a << "-" << b << "-" << c << endl;
}
```

<details><summary>参考答案</summary>

输出：

```cpp
12-abc-34
```

因为 `istringstream` 与普通输入流读取规则一致。

</details>

### 5. 综合应用题

解释为什么下面代码经常读出空串，并给出修正方法：

```cpp
int x;
string line;
cin >> x;
getline(cin, line);
```

<details><summary>参考答案</summary>

`cin >> x` 读完数字后，换行符仍留在输入缓冲区；紧接着 `getline` 看到这个换行符，就会读取一个空行。修正方法是在两者之间加入：

```cpp
cin.ignore(numeric_limits<streamsize>::max(), '\n');
```

</details>

### 6. 易错陷阱题

为什么下面写法不推荐？

```cpp
while (!in.eof()) {
    int x;
    in >> x;
    // use x
}
```

<details><summary>参考答案</summary>

因为 `eof()` 只有在“尝试读取并失败后”才会置位，这意味着循环可能多执行一次，而且最后一次 `x` 可能读取失败。正确写法是：

```cpp
int x;
while (in >> x) {
    // use x
}
```

</details>

### 7. 概念陷阱题

`std::endl` 与 `"\n"` 的区别是什么？什么时候优先用哪一个？

<details><summary>参考答案</summary>

`std::endl` 会输出换行并立即 flush；`"\n"` 只是输出换行字符，不保证刷新。性能敏感场景通常优先用 `"\n"`；交互式程序或需要立即显示时使用 `std::endl` / `std::flush` 更合适。

</details>
