# LeetCode 题库整理

本目录用于配合当前 C++ / 数据结构与算法笔记体系进行刷题整理。每道题均按「暴力 -> 优化 -> 最优」三阶段组织，强调解题思维的演进过程，而不只是最终答案。

## 题目分类总览表

| 题号 | 题名 | 难度 | 关联课程知识点 | 文件路径 |
| --- | --- | --- | --- | --- |
| 1 | 两数之和 | Easy | 02_data_structures/02_arrays_linked_lists + 02_data_structures/07_hash_tables | problems/array_two_pointers/leetcode1_Two_Sum.cpp |
| 3 | 最长无重复子串 | Medium | 01_cpp_basics/03_arrays_strings + 02_data_structures/07_hash_tables | problems/array_two_pointers/leetcode3_Longest_Substring_Without_Repeating_Characters.cpp |
| 11 | 盛最多水的容器 | Medium | 02_data_structures/02_arrays_linked_lists + 02_data_structures/01_complexity_analysis | problems/array_two_pointers/leetcode11_Container_With_Most_Water.cpp |
| 15 | 三数之和 | Medium | 02_data_structures/02_arrays_linked_lists + 04_cs106B/03_sorting_searching | problems/array_two_pointers/leetcode15_3Sum.cpp |
| 17 | 电话号码字母组合 | Medium | 04_cs106B/02_recursion_advanced + 01_cpp_basics/03_arrays_strings | problems/backtracking/leetcode17_Letter_Combinations_of_a_Phone_Number.cpp |
| 19 | 删除链表倒数第 N 个节点 | Medium | 02_data_structures/02_arrays_linked_lists + 04_cs106B/04_pointer_structures | problems/linked_list/leetcode19_Remove_Nth_Node_From_End_of_List.cpp |
| 20 | 有效的括号 | Easy | 02_data_structures/03_stack_queue | problems/stack_monotonic/leetcode20_Valid_Parentheses.cpp |
| 21 | 合并两个有序链表 | Easy | 02_data_structures/02_arrays_linked_lists + 04_cs106B/04_pointer_structures | problems/linked_list/leetcode21_Merge_Two_Sorted_Lists.cpp |
| 39 | 组合总和 | Medium | 04_cs106B/02_recursion_advanced + 04_cs106B/07_algorithm_design | problems/backtracking/leetcode39_Combination_Sum.cpp |
| 42 | 接雨水 | Hard | 02_data_structures/02_arrays_linked_lists + 02_data_structures/03_stack_queue | problems/array_two_pointers/leetcode42_Trapping_Rain_Water.cpp |
| 46 | 全排列 | Medium | 04_cs106B/02_recursion_advanced + implementations/algorithms/backtracking.cpp | problems/backtracking/leetcode46_Permutations.cpp |
| 51 | N 皇后 | Hard | 04_cs106B/02_recursion_advanced + 04_cs106B/07_algorithm_design | problems/backtracking/leetcode51_N_Queens.cpp |
| 70 | 爬楼梯 | Easy | 04_cs106B/06_dynamic_programming | problems/dynamic_programming/leetcode70_Climbing_Stairs.cpp |
| 72 | 编辑距离 | Medium | 04_cs106B/06_dynamic_programming | problems/dynamic_programming/leetcode72_Edit_Distance.cpp |
| 76 | 最小覆盖子串 | Hard | 01_cpp_basics/03_arrays_strings + 02_data_structures/07_hash_tables | problems/array_two_pointers/leetcode76_Minimum_Window_Substring.cpp |
| 78 | 子集 | Medium | 04_cs106B/02_recursion_advanced | problems/backtracking/leetcode78_Subsets.cpp |
| 84 | 柱状图中最大的矩形 | Hard | 02_data_structures/03_stack_queue + 04_cs106B/07_algorithm_design | problems/stack_monotonic/leetcode84_Largest_Rectangle_in_Histogram.cpp |
| 98 | 验证二叉搜索树 | Medium | 02_data_structures/04_trees_bst | problems/binary_tree/leetcode98_Validate_Binary_Search_Tree.cpp |
| 102 | 层序遍历 | Medium | 02_data_structures/04_trees_bst + 02_data_structures/03_stack_queue | problems/binary_tree/leetcode102_Binary_Tree_Level_Order_Traversal.cpp |
| 104 | 二叉树的最大深度 | Easy | 02_data_structures/04_trees_bst + 04_cs106B/01_recursion_fundamentals | problems/binary_tree/leetcode104_Maximum_Depth_of_Binary_Tree.cpp |
| 105 | 由前序与中序构造二叉树 | Medium | 02_data_structures/04_trees_bst + 04_cs106B/07_algorithm_design | problems/binary_tree/leetcode105_Construct_Binary_Tree_from_Preorder_and_Inorder_Traversal.cpp |
| 112 | 路径总和 | Easy | 02_data_structures/04_trees_bst + 04_cs106B/01_recursion_fundamentals | problems/binary_tree/leetcode112_Path_Sum.cpp |
| 121 | 买卖股票系列 | Easy | 04_cs106B/06_dynamic_programming + 04_cs106B/07_algorithm_design | problems/dynamic_programming/leetcode121_Best_Time_to_Buy_and_Sell_Stock.cpp |
| 127 | 单词接龙 | Hard | 02_data_structures/08_graphs + 04_cs106B/05_graph_theory | problems/graph/leetcode127_Word_Ladder.cpp |
| 131 | 分割回文串 | Medium | 04_cs106B/02_recursion_advanced + 04_cs106B/06_dynamic_programming | problems/backtracking/leetcode131_Palindrome_Partitioning.cpp |
| 139 | 单词拆分 | Medium | 04_cs106B/06_dynamic_programming + 02_data_structures/07_hash_tables | problems/dynamic_programming/leetcode139_Word_Break.cpp |
| 141 | 链表中环的检测 | Easy | 02_data_structures/02_arrays_linked_lists + 04_cs106B/04_pointer_structures | problems/linked_list/leetcode141_Linked_List_Cycle.cpp |
| 146 | LRU 缓存 | Medium | 02_data_structures/02_arrays_linked_lists + 02_data_structures/07_hash_tables | problems/linked_list/leetcode146_LRU_Cache.cpp |
| 148 | 排序链表 | Medium | 02_data_structures/02_arrays_linked_lists + 04_cs106B/03_sorting_searching | problems/linked_list/leetcode148_Sort_List.cpp |
| 160 | 相交链表 | Easy | 02_data_structures/02_arrays_linked_lists + 04_cs106B/04_pointer_structures | problems/linked_list/leetcode160_Intersection_of_Two_Linked_Lists.cpp |
| 200 | 岛屿数量 | Medium | 02_data_structures/08_graphs + 04_cs106B/05_graph_theory | problems/graph/leetcode200_Number_of_Islands.cpp |
| 206 | 反转链表 | Easy | 02_data_structures/02_arrays_linked_lists + 04_cs106B/04_pointer_structures | problems/linked_list/leetcode206_Reverse_Linked_List.cpp |
| 207 | 课程表 | Medium | 02_data_structures/08_graphs + 04_cs106B/05_graph_theory | problems/graph/leetcode207_Course_Schedule.cpp |
| 230 | BST 第 K 小元素 | Medium | 02_data_structures/04_trees_bst | problems/binary_tree/leetcode230_Kth_Smallest_Element_in_a_BST.cpp |
| 232 | 用栈实现队列 | Easy | 02_data_structures/03_stack_queue | problems/stack_monotonic/leetcode232_Implement_Queue_using_Stacks.cpp |
| 236 | 最近公共祖先 | Medium | 02_data_structures/04_trees_bst + 04_cs106B/01_recursion_fundamentals | problems/binary_tree/leetcode236_Lowest_Common_Ancestor_of_a_Binary_Tree.cpp |
| 239 | 滑动窗口最大值 | Hard | 02_data_structures/03_stack_queue + 05_heap_priority_queue | problems/array_two_pointers/leetcode239_Sliding_Window_Maximum.cpp |
| 300 | 最长递增子序列 | Medium | 04_cs106B/06_dynamic_programming + 04_cs106B/03_sorting_searching | problems/dynamic_programming/leetcode300_Longest_Increasing_Subsequence.cpp |
| 312 | 戳气球 | Hard | 04_cs106B/06_dynamic_programming + 04_cs106B/07_algorithm_design | problems/dynamic_programming/leetcode312_Burst_Balloons.cpp |
| 416 | 0/1 背包 | Medium | 04_cs106B/06_dynamic_programming + 04_cs106B/07_algorithm_design | problems/dynamic_programming/leetcode416_Partition_Equal_Subset_Sum.cpp |
| 438 | 找到字符串中所有字母异位词 | Medium | 01_cpp_basics/03_arrays_strings + 02_data_structures/07_hash_tables | problems/array_two_pointers/leetcode438_Find_All_Anagrams_in_a_String.cpp |
| 496 | 下一个更大元素 | Easy | 02_data_structures/03_stack_queue + 02_data_structures/07_hash_tables | problems/stack_monotonic/leetcode496_Next_Greater_Element_I.cpp |
| 684 | 冗余连接 | Medium | 02_data_structures/08_graphs + implementations/data_structures/union_find.cpp | problems/graph/leetcode684_Redundant_Connection.cpp |
| 739 | 每日温度 | Medium | 02_data_structures/03_stack_queue | problems/stack_monotonic/leetcode739_Daily_Temperatures.cpp |
| 743 | 网络延迟时间 | Medium | 02_data_structures/08_graphs + implementations/algorithms/shortest_path.cpp | problems/graph/leetcode743_Network_Delay_Time.cpp |
| 1143 | 最长公共子序列 | Medium | 04_cs106B/06_dynamic_programming | problems/dynamic_programming/leetcode1143_Longest_Common_Subsequence.cpp |

## 刷题顺序建议

1. **先线性结构，后树图结构**：优先刷 `array_two_pointers`、`linked_list`、`stack_monotonic`，建立基础的数据结构操作与复杂度直觉。
2. **再刷树与图**：进入 `binary_tree` 与 `graph`，重点训练递归、分治、层序遍历、拓扑排序、最短路、并查集等模型。
3. **然后突破动态规划**：在已有递归和图搜索基础上，转入 `dynamic_programming`，重点掌握状态定义、转移方程、初始化与空间优化。
4. **最后强化回溯与综合建模**：完成 `backtracking`，训练搜索树剪枝、路径恢复、组合/排列/划分等问题。
5. **每题都按三阶段复盘**：不要只记最优解，要明确暴力法为什么慢、优化法解决了什么瓶颈、最优解利用了什么结构性质。

推荐具体顺序：

- 数组双指针：两数之和 -> 盛最多水的容器 -> 最长无重复子串 -> 找到字符串中所有字母异位词 -> 三数之和 -> 最小覆盖子串 -> 接雨水 -> 滑动窗口最大值
- 链表：反转链表 -> 合并两个有序链表 -> 链表中环的检测 -> 删除链表倒数第 N 个节点 -> 相交链表 -> 排序链表 -> LRU 缓存
- 栈与单调结构：有效的括号 -> 用栈实现队列 -> 下一个更大元素 -> 每日温度 -> 柱状图中最大的矩形
- 二叉树：二叉树的最大深度 -> 层序遍历 -> 路径总和 -> 验证二叉搜索树 -> BST 第 K 小元素 -> 最近公共祖先 -> 由前序与中序构造二叉树
- 图论：岛屿数量 -> 课程表 -> 冗余连接 -> 单词接龙 -> 网络延迟时间
- 动态规划：爬楼梯 -> 买卖股票系列 -> 最长公共子序列 -> 单词拆分 -> 0/1 背包 -> 最长递增子序列 -> 编辑距离 -> 戳气球
- 回溯：子集 -> 电话号码字母组合 -> 全排列 -> 组合总和 -> 分割回文串 -> N 皇后

## 各类题型的通用思维框架总结

### 1. 数组 / 双指针 / 滑动窗口
- 先问是否需要连续区间、左右边界、去重或有序性质。
- 若是固定窗口，优先考虑窗口统计量的增删维护；若是可变窗口，重点思考何时扩张、何时收缩。
- 若数组有序或可以排序，双指针往往能把 O(n^2) 枚举压缩为 O(n) 或 O(n log n)。

### 2. 链表
- 链表题核心通常不是值，而是指针关系。
- 优先考虑是否需要哑节点（dummy）、快慢指针、前驱指针、断链重连。
- 凡涉及“倒数第 k 个”“中点”“环”“相交”，都要第一时间想到双指针。

### 3. 栈 / 单调栈 / 队列
- 出现“匹配关系”“最近更大/更小元素”“延迟结算”时优先想栈。
- 单调栈的本质是为每个元素找到左右第一个破坏单调性的边界。
- 队列多用于 BFS 或滑动窗口；单调队列用于维护窗口最值。

### 4. 二叉树
- 树题优先问：是 DFS 还是 BFS？是“自顶向下传参数”还是“自底向上汇总结果”？
- 遇到 BST 要立即利用“中序有序”与“左小右大”的性质。
- 构造类问题常用“前序/后序确定根，中序切分左右子树”的分治思路。

### 5. 图论
- 先做建模：点是什么，边是什么，有向还是无向，带权还是不带权。
- 连通性常用 DFS/BFS/并查集；拓扑依赖用入度或 DFS 判环；最短路按权重选择 BFS / Dijkstra / Bellman-Ford。
- 图题难点通常不是代码，而是把题意翻译成图结构。

### 6. 动态规划
- 先定义状态：`dp[i]`、`dp[i][j]` 各代表什么。
- 再写转移：最后一步从哪里来？当前决策如何依赖过去？
- 最后处理初始化、遍历顺序、是否可以滚动优化空间。

### 7. 回溯
- 回溯的核心是搜索树：当前层做什么选择，下一层搜索什么状态。
- 三件套：路径 `path`、选择列表 `choices`、结束条件 `terminate`。
- 剪枝比“写出搜索”更重要：排序、去重、可行性判断、位运算状态压缩都能显著提速。
