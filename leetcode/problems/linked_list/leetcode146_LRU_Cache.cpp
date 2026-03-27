// ============================================================
// 题目：LRU 缓存 (LeetCode #146)
// 难度：Medium
// 关联课程：02_data_structures/02_arrays_linked_lists + 02_data_structures/07_hash_tables
// 核心考点：双向链表、哈希定位、缓存淘汰
// ============================================================

class Node {
public:
    int key, value;
    Node* prev;
    Node* next;
    Node(int k = 0, int v = 0) : key(k), value(v), prev(nullptr), next(nullptr) {}
};

// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。
// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。
// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。

namespace BruteForce {
class LRUCache {
    int capacity;
    vector<pair<int, int>> data;
public:
    LRUCache(int capacity) : capacity(capacity) {}
    int get(int key) {
        for (int i = 0; i < static_cast<int>(data.size()); ++i) {
            if (data[i].first == key) {
                int value = data[i].second;
                auto item = data[i];
                data.erase(data.begin() + i);
                data.push_back(item);
                return value;
            }
        }
        return -1;
    }
    void put(int key, int value) {
        for (int i = 0; i < static_cast<int>(data.size()); ++i) {
            if (data[i].first == key) {
                data.erase(data.begin() + i);
                break;
            }
        }
        if (static_cast<int>(data.size()) == capacity) data.erase(data.begin());
        data.push_back({key, value});
    }
};
}

// ── 解法二：优化 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 相比暴力法，这一步开始引入额外数据结构或中间状态缓存。
// 2. 优化重点是减少重复计算，或把一次区间扫描改成可复用的信息维护。
// 3. 这一版通常还不是最优，但已经能清晰体现优化方向。

namespace Better {
class LRUCache {
    int capacity;
    list<pair<int, int>> order;
    unordered_map<int, list<pair<int, int>>::iterator> pos;
public:
    LRUCache(int capacity) : capacity(capacity) {}
    int get(int key) {
        if (!pos.count(key)) return -1;
        auto it = pos[key];
        int value = it->second;
        order.splice(order.end(), order, it);
        return value;
    }
    void put(int key, int value) {
        if (pos.count(key)) {
            auto it = pos[key];
            it->second = value;
            order.splice(order.end(), order, it);
            return;
        }
        if (static_cast<int>(order.size()) == capacity) {
            pos.erase(order.front().first);
            order.pop_front();
        }
        order.push_back({key, value});
        pos[key] = prev(order.end());
    }
};
}

// ── 解法三：最优解 ── 时间 O(?), 空间 O(?)
// 思路：
// 1. 先抓住题目的结构性质，例如单调性、递推关系、图连通性或有序性。
// 2. 再用最合适的数据结构/算法模型把核心操作压到最低复杂度。
// 3. 写代码时重点关注边界条件、状态定义和每一步转移为什么成立。

namespace Optimal {
class LRUCache {
    int capacity;
    unordered_map<int, Node*> cache;
    Node* head;
    Node* tail;
    void remove(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
    void insert_to_tail(Node* node) {
        node->prev = tail->prev;
        node->next = tail;
        tail->prev->next = node;
        tail->prev = node;
    }
public:
    LRUCache(int capacity) : capacity(capacity) {
        head = new Node();
        tail = new Node();
        head->next = tail;
        tail->prev = head;
    }
    int get(int key) {
        if (!cache.count(key)) return -1;
        Node* node = cache[key];
        remove(node);
        insert_to_tail(node);
        return node->value;
    }
    void put(int key, int value) {
        if (cache.count(key)) {
            Node* node = cache[key];
            node->value = value;
            remove(node);
            insert_to_tail(node);
            return;
        }
        if (static_cast<int>(cache.size()) == capacity) {
            Node* lru = head->next;
            remove(lru);
            cache.erase(lru->key);
            delete lru;
        }
        Node* node = new Node(key, value);
        cache[key] = node;
        insert_to_tail(node);
    }
};
}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：02_data_structures/02_arrays_linked_lists + 02_data_structures/07_hash_tables；双向链表、哈希定位、缓存淘汰。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
