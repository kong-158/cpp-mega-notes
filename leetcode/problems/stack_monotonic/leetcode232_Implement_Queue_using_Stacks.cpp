// ============================================================
// 题目：用栈实现队列 (LeetCode #232)
// 难度：Easy
// 关联课程：02_data_structures/03_stack_queue
// 核心考点：栈模拟队列、摊还分析、数据结构转换
// ============================================================

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class MyQueue {
    vector<int> data;
public:
    void push(int x) { data.push_back(x); }
    int pop() { int v = data.front(); data.erase(data.begin()); return v; }
    int peek() { return data.front(); }
    bool empty() { return data.empty(); }
};
}

// ── 解法二：优化 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 相比暴力法，这一步开始引入额外数据结构或中间状态缓存。
// 2. 优化重点是减少重复计算，或把一次区间扫描改成可复用的信息维护。
// 3. 这一版通常还不是最优，但已经能清晰体现优化方向。

namespace Better {
class MyQueue {
    stack<int> in, out;
    void move() {
        if (out.empty()) while (!in.empty()) { out.push(in.top()); in.pop(); }
    }
public:
    void push(int x) { in.push(x); }
    int pop() { move(); int v = out.top(); out.pop(); return v; }
    int peek() { move(); return out.top(); }
    bool empty() { return in.empty() && out.empty(); }
};
}

// ── 解法三：最优解 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 先抓住题目的结构性质，例如单调性、递推关系、图连通性或有序性。
// 2. 再用最合适的数据结构/算法模型把核心操作压到最低复杂度。
// 3. 写代码时重点关注边界条件、状态定义和每一步转移为什么成立。

namespace Optimal {
class MyQueue {
    stack<int> input_stack;
    stack<int> output_stack;
    void transferIfNeeded() {
        if (!output_stack.empty()) return;
        while (!input_stack.empty()) { output_stack.push(input_stack.top()); input_stack.pop(); }
    }
public:
    MyQueue() = default;
    void push(int x) { input_stack.push(x); }
    int pop() { transferIfNeeded(); int front_value = output_stack.top(); output_stack.pop(); return front_value; }
    int peek() { transferIfNeeded(); return output_stack.top(); }
    bool empty() { return input_stack.empty() && output_stack.empty(); }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：02_data_structures/03_stack_queue；栈模拟队列、摊还分析、数据结构转换。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
