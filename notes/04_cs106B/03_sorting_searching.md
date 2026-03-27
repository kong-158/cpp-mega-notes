# 03 Sorting & Searching：从无序扫描到利用结构

> 参考覆盖基线：CS106B searching/sorting lectures、Big-O 指南、binary search、merge sort、quicksort。  
> 本节定位：理解“排序不是终点，而是暴露结构；有了结构，搜索才会质变”。

---

## 模块一：正文讲解

### 1. 为什么 sorting 和 searching 总放在一起

很多初学者把排序和查找看成两个独立技能：排序是把数组排整齐，查找是找某个值。CS106B 更强调二者的联系：排序的真正意义，不是让数据“好看”，而是让数据产生可利用的规律。有序性一旦建立，很多原本只能线性或平方级完成的任务，就能下降到 `O(log n)` 或 `O(n)`。

算法思维的进化过程通常是：

- 暴力查找：从头扫到尾；
- 利用有序性：binary search；
- 暴力排序：反复比较交换；
- 利用分治：merge sort / quicksort；
- 将排序结果作为其他算法的预处理。

### 2. 线性查找：最稳的 baseline

线性查找适用于无序数组。它的思路非常直接：逐个比较，找到即停，否则扫描完返回失败。

```cpp
#include <iostream>
#include <vector>
using namespace std;

int linearSearch(const vector<int>& data, int target) {
    for (int i = 0; i < static_cast<int>(data.size()); ++i) {
        if (data[i] == target) {
            return i;
        }
    }
    return -1;
}
```

#### 代码解析

- 无需任何前提；
- 最坏情况下检查全部元素；
- 适合作为所有搜索问题的 baseline。

#### 易错点

- 忘记未找到时返回 `-1` 或其他约定值；
- 把元素值当下标返回；
- 不去思考“数据是否可先排序”。

### 3. Binary Search：有序性带来的数量级下降

若数组已经有序，中间元素的比较结果就能告诉我们目标只可能在左边还是右边。每次都把候选区间减半，这就是 binary search 的本质。

```cpp
#include <iostream>
#include <vector>
using namespace std;

int binarySearch(const vector<int>& data, int target) {
    int left = 0;
    int right = static_cast<int>(data.size()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (data[mid] == target) {
            return mid;
        } else if (target < data[mid]) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    return -1;
}
```

#### 搜索区间缩减图

```text
[1 3 5 7 9 11 13 15]
 mid=7 -> target=13 在右边
[9 11 13 15]
 mid=11 -> target=13 在右边
[13 15]
 mid=13 -> 找到
```

#### 代码解析

- `left <= right` 表示区间非空；
- `mid = left + (right - left) / 2` 是防溢出写法；
- 关键不是记模板，而是理解“为什么能安全丢掉一半区间”。

#### 与暴力法对比

线性查找每次只能排除一个元素；binary search 每次能排除一半。数据一大，差距就是数量级的。

#### 易错点

- 忘记前提：必须有序；
- `mid` 更新后区间没有缩小，可能死循环；
- 找“第一个 >= x”或“最后一个 <= x”时不能直接照搬这个模板。

### 4. 排序的意义：暴露结构，而不只是重排元素

排序后的数组立刻拥有许多可利用性质：

- 相同元素相邻，便于去重；
- 可用 binary search / lower_bound；
- 两个有序数组能线性合并；
- 很多区间、双指针问题自然出现。

因此，CS106B 讲排序时，真正的重点不是背几种算法，而是理解：什么时候“先排序一下”能让整体解法发生质变。

### 5. Selection / Insertion：从朴素排序看局部有序

#### Selection Sort

每轮从未排序区间中找最小元素，放到前面。

```cpp
void selectionSort(vector<int>& data) {
    int n = static_cast<int>(data.size());
    for (int i = 0; i < n; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {
            if (data[j] < data[minIndex]) {
                minIndex = j;
            }
        }
        swap(data[i], data[minIndex]);
    }
}
```

#### Insertion Sort

维护前缀有序，把新元素插入正确位置。

```cpp
void insertionSort(vector<int>& data) {
    for (int i = 1; i < static_cast<int>(data.size()); ++i) {
        int key = data[i];
        int j = i - 1;

        while (j >= 0 && data[j] > key) {
            data[j + 1] = data[j];
            --j;
        }
        data[j + 1] = key;
    }
}
```

#### 代码解析

- selection sort 比较次数固定偏多，通常是 `O(n^2)`；
- insertion sort 在数据近乎有序时表现较好；
- 它们是理解“局部有序如何扩展到全局有序”的很好跳板。

#### 易错点

- 最小下标更新逻辑写错；
- 插入排序中最终落点 `j + 1` 常写错；
- 把交换次数与比较次数混为一谈。

### 6. Merge Sort：分治第一次完整登场

merge sort 的核心观察是：整体排序难，但“合并两个有序数组”很简单。因此我们先把数组拆小，直到单元素天然有序，再自底向上合并。

```text
                [38 27 43 3 9 82 10]
                /                  \
        [38 27 43]               [3 9 82 10]
         /      \                /        \
      [38]    [27 43]         [3 9]     [82 10]
```

```cpp
#include <iostream>
#include <vector>
using namespace std;

void merge(vector<int>& data, int left, int mid, int right) {
    vector<int> temp;
    int i = left, j = mid + 1;

    while (i <= mid && j <= right) {
        if (data[i] <= data[j]) temp.push_back(data[i++]);
        else temp.push_back(data[j++]);
    }
    while (i <= mid) temp.push_back(data[i++]);
    while (j <= right) temp.push_back(data[j++]);

    for (int k = 0; k < static_cast<int>(temp.size()); ++k) {
        data[left + k] = temp[k];
    }
}

void mergeSort(vector<int>& data, int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    mergeSort(data, left, mid);
    mergeSort(data, mid + 1, right);
    merge(data, left, mid, right);
}
```

#### 复杂度推导

递推式为：`T(n) = 2T(n/2) + O(n)`。因为每层合并总代价都是 `O(n)`，层数约 `log n`，所以总复杂度为 `O(n log n)`。

#### 易错点

- merge 时漏掉剩余元素；
- 拷回原数组位置偏移写错；
- 忽略辅助数组空间，merge sort 不是原地排序。

### 7. Quick Sort：先划分，再递归

quick sort 与 merge sort 一样都是分治，但关键步骤不同。它不是先排好再合并，而是先选 `pivot`，把数组划成“比 pivot 小”和“比 pivot 大”两部分，然后递归处理两边。

```cpp
#include <iostream>
#include <vector>
using namespace std;

int partition(vector<int>& data, int left, int right) {
    int pivot = data[right];
    int i = left;

    for (int j = left; j < right; ++j) {
        if (data[j] < pivot) {
            swap(data[i], data[j]);
            ++i;
        }
    }
    swap(data[i], data[right]);
    return i;
}

void quickSort(vector<int>& data, int left, int right) {
    if (left >= right) return;

    int pivotIndex = partition(data, left, right);
    quickSort(data, left, pivotIndex - 1);
    quickSort(data, pivotIndex + 1, right);
}
```

#### 代码解析

- `partition` 后 `pivot` 已位于最终位置；
- 若划分均匀，复杂度接近 `O(n log n)`；
- 若划分极端不平衡，最坏会退化到 `O(n^2)`。

#### 与暴力法对比

暴力排序只是盲目交换；quick sort 则通过 pivot 一次性建立局部结构，让后续递归有了明确边界与方向。

### 8. 排序与搜索的核心不是“会写”，而是“会选”

CS106B 想培养的不是背下五六种排序，而是判断：

- 是否值得先排序？
- 排序后是否能把原问题复杂度降下来？
- 是否需要稳定性？是否在意最坏情况？
- 是要任意查找、范围查找，还是首尾边界查找？

算法设计的关键，始终在于利用结构。

---

## 模块二：深度拓展

### 1. Stanford 专属：排序常作为预处理

Stanford 风格里，sorting 很多时候只是前菜：先排序，再用双指针、二分、合并、扫描线等方法解决更大问题。它强调的是“排序带来结构”，而不是“排序本身很帅”。

### 2. 经典面试题映射

本节可映射到 `Binary Search`、`Search Insert Position`、`Merge Intervals`、`Two Sum II`、`Kth Largest`、`Count Inversions` 等问题。

### 3. 工程中的体现

数据库索引、日志排序、范围检索、搜索服务 posting list 合并、排行榜更新等场景都离不开排序与高效查找。binary search 也常被推广为“二分答案”，远不止数组找数。

---

## 模块三：课程融合注记

### 1. 与 SJTU 数据结构的关系

排序查找章节建立在数组、向量、复杂度分析之上。SJTU 数据结构告诉你不同结构访问成本；CS106B 进一步追问如何在这些成本约束下设计更优流程。

### 2. 用 CS106L 改写 CS106B 代码

现代 C++ 中很多操作可直接使用标准库：`std::sort`、`std::stable_sort`、`std::binary_search`、`std::lower_bound`、lambda comparator。这能把注意力从样板代码转移到算法思想本身。

### 3. 与 SJTU 程设基础语法结合

本章很考验下标边界、循环不变量、函数拆分、递归参数设计等基础能力。应试里常能写出“差不多能跑”的代码，但 CS106B 更要求边界严谨、复杂度说清。

---

## 模块四：检测题目

### 1. 概念辨析题

为什么说 binary search 的本质不是“在数组中找数”，而是“利用单调结构排除一半候选空间”？

<details><summary>参考答案</summary>

因为 binary search 真正依赖的是：对某个中点做判断后，能确定一半区间一定不可能包含答案。数组有序只是最常见场景，本质是单调性而非数组本身。

</details>

### 2. 手写代码题

写一个函数 `int firstGreaterEqual(const vector<int>& v, int target)`，返回第一个大于等于 `target` 的位置。

<details><summary>参考答案</summary>

```cpp
int firstGreaterEqual(const vector<int>& v, int target) {
    int left = 0, right = (int)v.size() - 1, ans = -1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (v[mid] >= target) {
            ans = mid;
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    return ans;
}
```

</details>

### 3. 复杂度分析题

请完整说明 merge sort 为什么是 `O(n log n)`。

<details><summary>参考答案</summary>

每次把规模为 `n` 的问题拆成两个 `n/2` 子问题，递推式为 `T(n)=2T(n/2)+O(n)`。其中 `O(n)` 来自 merge。递归树每层总代价都是 `O(n)`，层数约为 `log n`，所以总时间复杂度为 `O(n log n)`。

</details>

### 4. 输出预测题

对数组 `{4, 2, 7, 1}` 执行一次以最后元素为 pivot 的 Lomuto `partition`，结果数组是什么？

<details><summary>参考答案</summary>

pivot 为 `1`，前面三个元素都不小于它，因此最后只会把 `1` 与首元素交换，结果为 `{1, 2, 7, 4}`。

</details>

### 5. 综合应用题

“排序 + 双指针”相比双重循环暴力法，为什么常能把问题从 `O(n^2)` 降到 `O(n log n)`？

<details><summary>参考答案</summary>

因为排序后序列有序，指针移动能一次排除大量不可能情况，不必再枚举所有二元组。总复杂度通常是排序 `O(n log n)` 加上线性扫描 `O(n)`，整体为 `O(n log n)`。

</details>

### 6. 易错陷阱题

判断正误：quick sort 总是 `O(n log n)`，因为它每次都会把数组一分为二。

<details><summary>参考答案</summary>

错误。只有 pivot 划分较均匀时才接近 `O(n log n)`；若每次都极度不平衡，最坏会退化到 `O(n^2)`。

</details>

### 7. 易错陷阱题

为什么 `mid = left + (right - left) / 2` 比 `(left + right) / 2` 更推荐？

<details><summary>参考答案</summary>

因为前者能避免 `left + right` 可能发生的整数溢出，是更安全的工业写法。

</details>
