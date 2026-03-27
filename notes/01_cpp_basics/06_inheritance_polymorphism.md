# 06 Inheritance and Polymorphism：继承层次、代码复用与运行时绑定

> 对应教材主线：继承、多态、虚函数、抽象类等内容。  
> 本节目标：理解“类之间也可以存在层次关系”，掌握继承的语义、成员可见性、构造析构顺序、函数重写、虚函数与动态绑定，建立面向对象设计中“统一接口，多种实现”的核心观念。

---

## 模块一：正文讲解

如果说类与对象解决的是“如何把一个实体的数据与操作组织在一起”，那么继承和多态解决的则是“多个相关实体之间如何组织共性与个性”。《C++程序设计：思想与方法》在这一章中强调：当若干类之间具有明显的“is-a”关系时，可以把共同属性和共同操作提取到基类，再由派生类扩展各自特有的部分。这样既提高代码复用度，也让程序结构更清晰。

继承的定义可以概括为：**在保留已有类成员的基础上，建立新类并添加或改写功能**。被继承的类称为基类（base class），继承得到的新类称为派生类（derived class）。派生类天然拥有基类中适当可访问的成员，因此它不是从零开始设计，而是建立在已有抽象之上。

先看一个最基础的例子：

```cpp
#include <iostream>
using namespace std;

class Person {
protected:
    string name;
    int age;

public:
    Person(string n = "", int a = 0) {
        name = n;
        age = a;
    }

    void showBasic() const {
        cout << "姓名：" << name << ", 年龄：" << age << endl;
    }
};

class Student : public Person {
private:
    int id;

public:
    Student(string n, int a, int i) : Person(n, a) {
        id = i;
    }

    void showStudent() const {
        showBasic();
        cout << "学号：" << id << endl;
    }
};

int main() {
    Student s("Alice", 18, 2024001);
    s.showStudent();
    return 0;
}
```

这段代码说明，`Student` 作为 `Person` 的派生类，不需要重新定义 `name`、`age` 和 `showBasic()`，只需在此基础上增加学号 `id` 和新的展示函数。这里的原理是：继承让共性在基类中集中表达，派生类只处理差异化部分。教材很强调，这样做不仅省代码，更重要的是让类层次的逻辑更符合现实概念结构。

继承方式会影响基类成员在派生类中的可见性。最常见的是 `public` 继承，它表示“派生类是一种基类”。在 `public` 继承中，基类的 `public` 成员在派生类中仍为 `public`，`protected` 成员仍为 `protected`，而 `private` 成员不能被派生类直接访问。教材经常通过表格和判断题考查这一点。

`protected` 访问级别是继承章节的关键补充。它介于 `private` 与 `public` 之间：类外不可直接访问，但派生类内部可以访问。这个机制的意义在于，基类希望把某些成员暴露给“后代类”，但不暴露给普通外部代码。上例中 `name` 和 `age` 之所以放在 `protected`，正是为了允许 `Student` 继续使用这些状态。

构造函数和析构函数在继承体系中具有固定顺序：**先构造基类，再构造派生类；析构时顺序相反**。这是因为派生类对象中包含基类子对象，必须先把基础部分建好，才能构造扩展部分；销毁时则应先销毁扩展部分，再销毁基础部分。

```cpp
#include <iostream>
using namespace std;

class Base {
public:
    Base() { cout << "Base构造" << endl; }
    ~Base() { cout << "Base析构" << endl; }
};

class Derived : public Base {
public:
    Derived() { cout << "Derived构造" << endl; }
    ~Derived() { cout << "Derived析构" << endl; }
};

int main() {
    Derived d;
    return 0;
}
```

运行顺序是：先输出 `Base构造`，再输出 `Derived构造`；程序结束时先输出 `Derived析构`，再输出 `Base析构`。这类输出预测题是 SJTU 很喜欢出的经典题型。

继承之后，派生类可以定义与基类同名的成员函数。当函数签名相同且用于替代基类版本时，这称为**重写**（override）。但如果只是普通同名而没有使用虚函数机制，那么通过基类指针或引用调用时，默认仍按静态类型决定调用版本。要实现真正的运行时多态，就必须使用 `virtual`。

多态的核心定义是：**同一接口，在不同对象上表现出不同行为**。其原理依赖动态绑定，也就是程序运行时根据对象的真实类型决定调用哪个函数实现，而不是编译时仅看指针或引用的静态类型。

```cpp
#include <iostream>
using namespace std;

class Shape {
public:
    // 虚函数：允许派生类重写，并支持动态绑定
    virtual double area() const {
        return 0;
    }
};

class Rectangle : public Shape {
private:
    double width;
    double height;

public:
    Rectangle(double w, double h) : width(w), height(h) {}

    double area() const override {
        return width * height;
    }
};

class Circle : public Shape {
private:
    double radius;

public:
    Circle(double r) : radius(r) {}

    double area() const override {
        return 3.1415926 * radius * radius;
    }
};

int main() {
    Shape* p1 = new Rectangle(3, 4);
    Shape* p2 = new Circle(2);

    cout << p1->area() << endl;
    cout << p2->area() << endl;

    delete p1;
    delete p2;
    return 0;
}
```

这里 `p1` 和 `p2` 的静态类型都是 `Shape*`，但它们实际指向的对象类型不同。由于 `area()` 是虚函数，调用 `p1->area()` 时会在运行时分派到 `Rectangle::area()`，调用 `p2->area()` 时则分派到 `Circle::area()`。这就是多态最本质的价值：**让统一接口与具体实现解耦**。

如果基类中的某个函数只定义接口，不给出具体实现，可以把它声明为纯虚函数，即在声明末尾写 `= 0`。包含纯虚函数的类称为抽象类，不能直接创建对象。抽象类的意义在于：它只负责规定“派生类必须实现哪些行为”，而不承担具体实现本身。

```cpp
class Animal {
public:
    virtual void speak() const = 0;
};
```

这种设计非常适合表达“所有动物都会叫，但不同动物叫法不同”之类的统一接口需求。教材在这里通常希望学生理解：抽象类表达的是一种接口层次，而不是具体实例。

虚析构函数是继承与多态中的重要工程细节。如果一个类打算被当作基类使用，并且可能通过基类指针删除派生类对象，那么基类析构函数应声明为 `virtual`。否则通过基类指针 `delete` 派生类对象时，可能只调用基类析构，导致派生类部分资源未释放。这个点虽然略偏工程化，但在教材和考试中都可能作为概念题出现。

对象切片（object slicing）则是另一个常见陷阱。当把派生类对象按值赋给基类对象时，派生类新增部分会被切掉，只保留基类部分。因此多态通常应通过基类指针或引用来实现，而不是按值复制。

函数覆盖与隐藏也容易混淆。若派生类定义了与基类同名函数，即便参数不同，也可能隐藏基类同名函数集合。教材常用这类题考查你是否真正理解“重载、隐藏、重写”三者差别。

总的来说，继承与多态真正重要的，不是记住 `virtual` 和 `public` 这些关键字，而是建立以下图景：类不仅可以封装单个实体，还可以形成层次；层次中的共同接口可以在运行时面向不同对象呈现不同行为。正是这种能力，才让面向对象程序具备扩展性和统一性。

### 易错点总结

第一，把继承关系误当作“会用就继承”，忽略是否真有 is-a 关系。  
第二，分不清重载、重写、隐藏三个概念。  
第三，以为基类 `private` 成员会被派生类直接继承并访问。  
第四，忘记基类先构造、后析构的顺序。  
第五，基类函数未声明为 `virtual` 却误以为会发生动态绑定。  
第六，通过基类指针删除派生类对象，却没有虚析构函数。  
第七，按值把派生类赋给基类对象，导致对象切片却未察觉。

---

## 模块二：应试考点

继承与多态是 SJTU C++ 期末中最具“概念辨析 + 代码理解”双重特征的章节之一。

首先，**继承方式与成员访问权限** 是传统高频题。考试常要求填写：`public` / `protected` / `private` 继承后，基类 `public`、`protected` 成员在派生类中的访问属性如何变化。评分关键词通常包括“`private` 成员不能被派生类直接访问”“`public` 继承保持 is-a 关系”。

其次，**构造与析构顺序** 几乎每年都会以输出题出现。老师常写一个基类、一个派生类，分别在构造析构中输出标记字符，让你写出最终输出顺序。评分点很明确：先基类构造，再派生类构造；析构时相反。

第三，**虚函数与动态绑定** 是本章核心考点。常见题目是给出基类指针指向派生类对象，调用某成员函数，要求判断调用哪个版本。评分关键词是“若基类函数为虚函数，则根据对象实际类型动态绑定；否则按指针/引用静态类型决定”。

第四，**抽象类与纯虚函数** 常作为概念判断题。比如：抽象类能否定义对象？纯虚函数是否一定没有函数体？只要写清“含纯虚函数的类不能实例化”，就抓住了关键。

第五，**虚析构函数** 属于容易被忽视的提升点。SJTU 题目如果考到，往往不会要求复杂代码实现，而是考为什么基类析构函数应为虚函数。标准答案关键词是“通过基类指针删除派生类对象时，确保派生类析构函数也被调用”。

第六，**重写与隐藏** 也是期末常见辨析点。教材原文风格很强调语义清楚，因此只要函数名字相同不代表就一定发生多态。必须看参数表、是否为虚函数、调用方式等。

### 历年常见题型举例

1. 填表说明不同继承方式下成员访问属性变化。  
2. 写出基类与派生类构造/析构输出顺序。  
3. 判断某次函数调用是否发生动态绑定。  
4. 说明纯虚函数、抽象类的含义。  
5. 改错：基类析构未写虚函数、误用按值传参破坏多态。  
6. 设计一个简单类层次，如 Shape / Circle / Rectangle。  
7. 区分函数重载、重写、隐藏。

---

## 模块三：课程融合注记

这一章在四门课程体系中的作用，更多体现为“抽象层次的提升”而不是单纯增加语法点。

与 **SJTU 数据结构** 的联系不如数组、指针那样直接，但在 ADT 抽象设计中仍有意义。比如可把不同线性表、不同树结构统一放在某种抽象接口之下，从而在概念上形成“统一操作，不同实现”的视角。不过传统数据结构课更多强调实现本身，而不是用继承层次组织所有结构。

与 **Stanford CS106L** 的联系则体现在对面向对象边界的现代理解。CS106L 往往会提醒：继承不是复用代码的唯一手段，很多时候组合（composition）更合适；同时，虚析构、覆盖说明符 `override`、接口设计规范等，都属于现代 C++ 对本章知识的工程化强化。

与 **Stanford CS106B** 的联系主要体现在统一接口的思维方式。CS106B 中虽不一定重度依赖传统继承体系，但“同一抽象接口下允许多种具体策略和结构共存”的思想，会不断以容器接口、比较器、策略对象等形式出现。换句话说，多态思想并不只存在于 OOP 语法中，而是一种更广义的抽象方法。

因此，本节从四门课视角看，可以理解为：SJTU 课程先把类的层次结构和运行时多态讲清楚，CS106L 教你什么时候应谨慎使用继承、如何写得更安全，CS106B 则把“统一接口、多种实现”的思想迁移到更广泛的算法与抽象设计中。

---

## 模块四：检测题目

### 1. 概念辨析题

判断：若基类和派生类中有同名成员函数，则一定发生运行时多态。

<details><summary>参考答案</summary>

错误。只有当基类函数被声明为 `virtual`，并且通过基类指针或引用调用时，才会发生运行时多态。仅仅同名并不足以形成动态绑定。

</details>

### 2. 手写代码题

补全下面类层次，使 `Dog` 重写 `speak()`。

```cpp
class Animal {
public:
    virtual void speak() const {
        cout << "Animal" << endl;
    }
};

class Dog : public Animal {
public:
    // 请补全
};
```

<details><summary>参考答案</summary>

```cpp
class Dog : public Animal {
public:
    void speak() const override {
        cout << "Woof" << endl;
    }
};
```

</details>

### 3. 复杂度分析题

设一个基类指针数组中存放 `n` 个图形对象地址，循环调用每个对象的 `area()` 一次。若每次 `area()` 计算时间为常数，分析整体时间复杂度并写出推导过程。

<details><summary>参考答案</summary>

循环执行 `n` 次，每次虚函数调用虽有动态绑定开销，但通常视为常数时间。因此总操作次数约为 `c * n`，时间复杂度为 **O(n)**。

</details>

### 4. 输出预测题

写出下列程序输出结果。

```cpp
#include <iostream>
using namespace std;

class Base {
public:
    Base() { cout << "B"; }
    ~Base() { cout << "b"; }
};

class Derived : public Base {
public:
    Derived() { cout << "D"; }
    ~Derived() { cout << "d"; }
};

int main() {
    Derived x;
    return 0;
}
```

<details><summary>参考答案</summary>

输出结果为：

```cpp
BDdb
```

先基类构造 `B`，再派生类构造 `D`；销毁时先派生类析构 `d`，再基类析构 `b`。

</details>

### 5. 综合应用题

设计一个抽象基类 `Shape`，包含纯虚函数 `double area() const`，并派生出 `Circle` 类实现面积计算。

<details><summary>参考答案</summary>

```cpp
class Shape {
public:
    virtual double area() const = 0;
    virtual ~Shape() {}
};

class Circle : public Shape {
private:
    double r;
public:
    Circle(double radius) : r(radius) {}

    double area() const override {
        return 3.1415926 * r * r;
    }
};
```

</details>

### 6. 易错陷阱题

指出下面代码的风险。

```cpp
class Base {
public:
    ~Base() {}
};

class Derived : public Base {
public:
    ~Derived() {
        // 假设这里释放资源
    }
};
```

<details><summary>参考答案</summary>

若通过 `Base* p = new Derived; delete p;` 删除对象，由于基类析构函数不是虚函数，可能只调用 `Base::~Base()`，导致 `Derived` 部分资源未释放。应把基类析构函数声明为 `virtual`。

</details>

### 7. 辨析题

为什么多态通常通过“基类指针/引用”而不是“基类对象”实现？

<details><summary>参考答案</summary>

因为按值使用基类对象时，派生类对象会发生对象切片，只保留基类部分，无法保留派生类特有行为。使用基类指针或引用才能在保留统一接口的同时指向真实派生对象，并触发动态绑定。

</details>