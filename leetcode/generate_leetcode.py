from pathlib import Path
import re

base = Path(r'c:/Users/lenovo/Desktop/CS106L/cpp-mega-notes/leetcode')
problems_base = base / 'problems'

category_dirs = [
    'array_two_pointers',
    'linked_list',
    'stack_monotonic',
    'binary_tree',
    'graph',
    'dynamic_programming',
    'backtracking',
]
for d in category_dirs:
    (problems_base / d).mkdir(parents=True, exist_ok=True)

header = '#include <algorithm>\n#include <climits>\n#include <deque>\n#include <functional>\n#include <list>\n#include <numeric>\n#include <queue>\n#include <stack>\n#include <string>\n#include <unordered_map>\n#include <unordered_set>\n#include <utility>\n#include <vector>\nusing namespace std;\n\n'

listnode = 'struct ListNode {\n    int val;\n    ListNode* next;\n    ListNode() : val(0), next(nullptr) {}\n    ListNode(int x) : val(x), next(nullptr) {}\n    ListNode(int x, ListNode* next) : val(x), next(next) {}\n};\n\n'

treenode = 'struct TreeNode {\n    int val;\n    TreeNode* left;\n    TreeNode* right;\n    TreeNode() : val(0), left(nullptr), right(nullptr) {}\n    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}\n    TreeNode(int x, TreeNode* left, TreeNode* right) : val(x), left(left), right(right) {}\n};\n\n'

problems = []


def add_problem(category, filename, zh, num, diff, course, points, body):
    problems.append((category, filename, zh, num, diff, course, points, body))


def fname(num, english):
    return f'leetcode{num}_{english}.cpp'


add_problem('array_two_pointers', fname(1, 'Two_Sum'), '两数之和', 1, 'Easy', '02_data_structures/02_arrays_linked_lists + 02_data_structures/07_hash_tables', '数组遍历、哈希表查找、空间换时间', r'''
namespace BruteForce {
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            for (int j = i + 1; j < static_cast<int>(nums.size()); ++j) {
                if (nums[i] + nums[j] == target) return {i, j};
            }
        }
        return {};
    }
};
}

namespace Better {
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        vector<pair<int, int>> arr;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) arr.push_back({nums[i], i});
        sort(arr.begin(), arr.end());
        int left = 0, right = static_cast<int>(arr.size()) - 1;
        while (left < right) {
            long long sum = static_cast<long long>(arr[left].first) + arr[right].first;
            if (sum == target) return {arr[left].second, arr[right].second};
            if (sum < target) ++left;
            else --right;
        }
        return {};
    }
};
}

namespace Optimal {
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> index_of;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            int need = target - nums[i];
            if (index_of.count(need)) return {index_of[need], i};
            index_of[nums[i]] = i;
        }
        return {};
    }
};
}
''')

add_problem('array_two_pointers', fname(15, '3Sum'), '三数之和', 15, 'Medium', '02_data_structures/02_arrays_linked_lists + 04_cs106B/03_sorting_searching', '排序、双指针、去重', r'''
namespace BruteForce {
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> ans;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            for (int j = i + 1; j < static_cast<int>(nums.size()); ++j) {
                for (int k = j + 1; k < static_cast<int>(nums.size()); ++k) {
                    if (nums[i] + nums[j] + nums[k] == 0) ans.push_back({nums[i], nums[j], nums[k]});
                }
            }
        }
        sort(ans.begin(), ans.end());
        ans.erase(unique(ans.begin(), ans.end()), ans.end());
        return ans;
    }
};
}

namespace Better {
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> ans;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            unordered_set<int> seen;
            for (int j = i + 1; j < static_cast<int>(nums.size()); ++j) {
                int need = -nums[i] - nums[j];
                if (seen.count(need)) ans.push_back({nums[i], need, nums[j]});
                seen.insert(nums[j]);
            }
        }
        for (auto& v : ans) sort(v.begin(), v.end());
        sort(ans.begin(), ans.end());
        ans.erase(unique(ans.begin(), ans.end()), ans.end());
        return ans;
    }
};
}

namespace Optimal {
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> ans;
        int n = static_cast<int>(nums.size());
        for (int i = 0; i < n; ++i) {
            if (nums[i] > 0) break;
            if (i > 0 && nums[i] == nums[i - 1]) continue;
            int left = i + 1, right = n - 1;
            while (left < right) {
                int sum = nums[i] + nums[left] + nums[right];
                if (sum == 0) {
                    ans.push_back({nums[i], nums[left], nums[right]});
                    ++left; --right;
                    while (left < right && nums[left] == nums[left - 1]) ++left;
                    while (left < right && nums[right] == nums[right + 1]) --right;
                } else if (sum < 0) {
                    ++left;
                } else {
                    --right;
                }
            }
        }
        return ans;
    }
};
}
''')

add_problem('array_two_pointers', fname(42, 'Trapping_Rain_Water'), '接雨水', 42, 'Hard', '02_data_structures/02_arrays_linked_lists + 02_data_structures/03_stack_queue', '前后缀最大值、双指针、单调结构思想', r'''
namespace BruteForce {
class Solution {
public:
    int trap(vector<int>& height) {
        int n = static_cast<int>(height.size());
        int water = 0;
        for (int i = 0; i < n; ++i) {
            int left_max = 0, right_max = 0;
            for (int l = 0; l <= i; ++l) left_max = max(left_max, height[l]);
            for (int r = i; r < n; ++r) right_max = max(right_max, height[r]);
            water += min(left_max, right_max) - height[i];
        }
        return water;
    }
};
}

namespace Better {
class Solution {
public:
    int trap(vector<int>& height) {
        int n = static_cast<int>(height.size());
        if (n == 0) return 0;
        vector<int> left_max(n), right_max(n);
        left_max[0] = height[0];
        for (int i = 1; i < n; ++i) left_max[i] = max(left_max[i - 1], height[i]);
        right_max[n - 1] = height[n - 1];
        for (int i = n - 2; i >= 0; --i) right_max[i] = max(right_max[i + 1], height[i]);
        int water = 0;
        for (int i = 0; i < n; ++i) water += min(left_max[i], right_max[i]) - height[i];
        return water;
    }
};
}

namespace Optimal {
class Solution {
public:
    int trap(vector<int>& height) {
        int left = 0, right = static_cast<int>(height.size()) - 1;
        int left_max = 0, right_max = 0, water = 0;
        while (left < right) {
            if (height[left] < height[right]) {
                left_max = max(left_max, height[left]);
                water += left_max - height[left];
                ++left;
            } else {
                right_max = max(right_max, height[right]);
                water += right_max - height[right];
                --right;
            }
        }
        return water;
    }
};
}
''')

add_problem('array_two_pointers', fname(239, 'Sliding_Window_Maximum'), '滑动窗口最大值', 239, 'Hard', '02_data_structures/03_stack_queue + 05_heap_priority_queue', '滑动窗口、单调队列、堆', r'''
namespace BruteForce {
class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        vector<int> ans;
        for (int i = 0; i + k <= static_cast<int>(nums.size()); ++i) {
            int cur_max = nums[i];
            for (int j = i; j < i + k; ++j) cur_max = max(cur_max, nums[j]);
            ans.push_back(cur_max);
        }
        return ans;
    }
};
}

namespace Better {
class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        priority_queue<pair<int, int>> pq;
        vector<int> ans;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            pq.push({nums[i], i});
            while (!pq.empty() && pq.top().second <= i - k) pq.pop();
            if (i >= k - 1) ans.push_back(pq.top().first);
        }
        return ans;
    }
};
}

namespace Optimal {
class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        deque<int> dq;
        vector<int> ans;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            while (!dq.empty() && dq.front() <= i - k) dq.pop_front();
            while (!dq.empty() && nums[dq.back()] <= nums[i]) dq.pop_back();
            dq.push_back(i);
            if (i >= k - 1) ans.push_back(nums[dq.front()]);
        }
        return ans;
    }
};
}
''')

add_problem('array_two_pointers', fname(3, 'Longest_Substring_Without_Repeating_Characters'), '最长无重复子串', 3, 'Medium', '01_cpp_basics/03_arrays_strings + 02_data_structures/07_hash_tables', '滑动窗口、哈希计数、双指针', r'''
namespace BruteForce {
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int ans = 0;
        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            vector<int> freq(256, 0);
            for (int j = i; j < static_cast<int>(s.size()); ++j) {
                if (++freq[static_cast<unsigned char>(s[j])] > 1) break;
                ans = max(ans, j - i + 1);
            }
        }
        return ans;
    }
};
}

namespace Better {
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        unordered_set<char> window;
        int left = 0, ans = 0;
        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            while (window.count(s[right])) window.erase(s[left++]);
            window.insert(s[right]);
            ans = max(ans, right - left + 1);
        }
        return ans;
    }
};
}

namespace Optimal {
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        vector<int> last(256, -1);
        int left = 0, ans = 0;
        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            unsigned char c = static_cast<unsigned char>(s[right]);
            left = max(left, last[c] + 1);
            last[c] = right;
            ans = max(ans, right - left + 1);
        }
        return ans;
    }
};
}
''')

add_problem('array_two_pointers', fname(76, 'Minimum_Window_Substring'), '最小覆盖子串', 76, 'Hard', '01_cpp_basics/03_arrays_strings + 02_data_structures/07_hash_tables', '滑动窗口、计数数组、窗口收缩', r'''
namespace BruteForce {
class Solution {
public:
    string minWindow(string s, string t) {
        vector<int> need(128, 0);
        for (char c : t) ++need[c];
        int best_len = INT_MAX, best_start = 0;
        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            vector<int> freq(128, 0);
            for (int j = i; j < static_cast<int>(s.size()); ++j) {
                ++freq[s[j]];
                bool ok = true;
                for (int c = 0; c < 128; ++c) {
                    if (freq[c] < need[c]) {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    if (j - i + 1 < best_len) {
                        best_len = j - i + 1;
                        best_start = i;
                    }
                    break;
                }
            }
        }
        return best_len == INT_MAX ? "" : s.substr(best_start, best_len);
    }
};
}

namespace Better {
class Solution {
public:
    string minWindow(string s, string t) {
        unordered_map<char, int> need, window;
        for (char c : t) ++need[c];
        int valid = 0, left = 0, start = 0, len = INT_MAX;
        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            char c = s[right];
            if (need.count(c) && ++window[c] == need[c]) ++valid;
            while (valid == static_cast<int>(need.size())) {
                if (right - left + 1 < len) {
                    len = right - left + 1;
                    start = left;
                }
                char d = s[left++];
                if (need.count(d) && window[d]-- == need[d]) --valid;
            }
        }
        return len == INT_MAX ? "" : s.substr(start, len);
    }
};
}

namespace Optimal {
class Solution {
public:
    string minWindow(string s, string t) {
        vector<int> need(128, 0);
        for (char c : t) ++need[c];
        int missing = static_cast<int>(t.size());
        int left = 0, best_start = 0, best_len = INT_MAX;
        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            if (need[s[right]] > 0) --missing;
            --need[s[right]];
            while (missing == 0) {
                if (right - left + 1 < best_len) {
                    best_len = right - left + 1;
                    best_start = left;
                }
                ++need[s[left]];
                if (need[s[left]] > 0) ++missing;
                ++left;
            }
        }
        return best_len == INT_MAX ? "" : s.substr(best_start, best_len);
    }
};
}
''')

add_problem('array_two_pointers', fname(438, 'Find_All_Anagrams_in_a_String'), '找到字符串中所有字母异位词', 438, 'Medium', '01_cpp_basics/03_arrays_strings + 02_data_structures/07_hash_tables', '固定长度滑动窗口、频次数组、字符串比较', r'''
namespace BruteForce {
class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> ans;
        string sorted_p = p;
        sort(sorted_p.begin(), sorted_p.end());
        for (int i = 0; i + static_cast<int>(p.size()) <= static_cast<int>(s.size()); ++i) {
            string sub = s.substr(i, p.size());
            sort(sub.begin(), sub.end());
            if (sub == sorted_p) ans.push_back(i);
        }
        return ans;
    }
};
}

namespace Better {
class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> need(26, 0), window(26, 0), ans;
        for (char c : p) ++need[c - 'a'];
        int m = static_cast<int>(p.size());
        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            ++window[s[i] - 'a'];
            if (i >= m) --window[s[i - m] - 'a'];
            if (i >= m - 1 && window == need) ans.push_back(i - m + 1);
        }
        return ans;
    }
};
}

namespace Optimal {
class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> diff(26, 0), ans;
        for (char c : p) ++diff[c - 'a'];
        int left = 0, need = static_cast<int>(p.size());
        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            if (diff[s[right] - 'a'] > 0) --need;
            --diff[s[right] - 'a'];
            if (right - left + 1 > static_cast<int>(p.size())) {
                if (diff[s[left] - 'a'] >= 0) ++need;
                ++diff[s[left] - 'a'];
                ++left;
            }
            if (need == 0) ans.push_back(left);
        }
        return ans;
    }
};
}
''')

add_problem('array_two_pointers', fname(11, 'Container_With_Most_Water'), '盛最多水的容器', 11, 'Medium', '02_data_structures/02_arrays_linked_lists + 02_data_structures/01_complexity_analysis', '双指针、贪心、面积计算', r'''
namespace BruteForce {
class Solution {
public:
    int maxArea(vector<int>& height) {
        int ans = 0;
        for (int i = 0; i < static_cast<int>(height.size()); ++i) {
            for (int j = i + 1; j < static_cast<int>(height.size()); ++j) {
                ans = max(ans, min(height[i], height[j]) * (j - i));
            }
        }
        return ans;
    }
};
}

namespace Better {
class Solution {
public:
    int maxArea(vector<int>& height) {
        int n = static_cast<int>(height.size());
        int ans = 0;
        for (int i = 0; i < n; ++i) {
            int right_best = 0;
            for (int j = n - 1; j > i; --j) {
                if (height[j] > right_best) {
                    right_best = height[j];
                    ans = max(ans, min(height[i], height[j]) * (j - i));
                }
            }
        }
        return ans;
    }
};
}

namespace Optimal {
class Solution {
public:
    int maxArea(vector<int>& height) {
        int left = 0, right = static_cast<int>(height.size()) - 1, ans = 0;
        while (left < right) {
            ans = max(ans, min(height[left], height[right]) * (right - left));
            if (height[left] < height[right]) ++left;
            else --right;
        }
        return ans;
    }
};
}
''')

add_problem('linked_list', fname(206, 'Reverse_Linked_List'), '反转链表', 206, 'Easy', '02_data_structures/02_arrays_linked_lists + 04_cs106B/04_pointer_structures', '链表指针操作、迭代、递归', listnode + r'''
namespace BruteForce {
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        vector<int> vals;
        for (ListNode* cur = head; cur; cur = cur->next) vals.push_back(cur->val);
        ListNode dummy;
        ListNode* tail = &dummy;
        for (int i = static_cast<int>(vals.size()) - 1; i >= 0; --i) {
            tail->next = new ListNode(vals[i]);
            tail = tail->next;
        }
        return dummy.next;
    }
};
}

namespace Better {
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        ListNode* new_head = nullptr;
        while (head) {
            ListNode* next = head->next;
            head->next = new_head;
            new_head = head;
            head = next;
        }
        return new_head;
    }
};
}

namespace Optimal {
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        ListNode* prev = nullptr;
        ListNode* cur = head;
        while (cur) {
            ListNode* next = cur->next;
            cur->next = prev;
            prev = cur;
            cur = next;
        }
        return prev;
    }
};
}
''')

add_problem('linked_list', fname(21, 'Merge_Two_Sorted_Lists'), '合并两个有序链表', 21, 'Easy', '02_data_structures/02_arrays_linked_lists + 04_cs106B/04_pointer_structures', '链表合并、双指针、递归', listnode + r'''
namespace BruteForce {
class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        vector<int> vals;
        for (ListNode* p = list1; p; p = p->next) vals.push_back(p->val);
        for (ListNode* p = list2; p; p = p->next) vals.push_back(p->val);
        sort(vals.begin(), vals.end());
        ListNode dummy;
        ListNode* tail = &dummy;
        for (int v : vals) {
            tail->next = new ListNode(v);
            tail = tail->next;
        }
        return dummy.next;
    }
};
}

namespace Better {
class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        if (!list1) return list2;
        if (!list2) return list1;
        if (list1->val < list2->val) {
            list1->next = mergeTwoLists(list1->next, list2);
            return list1;
        }
        list2->next = mergeTwoLists(list1, list2->next);
        return list2;
    }
};
}

namespace Optimal {
class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        ListNode dummy;
        ListNode* tail = &dummy;
        while (list1 && list2) {
            if (list1->val <= list2->val) {
                tail->next = list1;
                list1 = list1->next;
            } else {
                tail->next = list2;
                list2 = list2->next;
            }
            tail = tail->next;
        }
        tail->next = list1 ? list1 : list2;
        return dummy.next;
    }
};
}
''')

add_problem('linked_list', fname(141, 'Linked_List_Cycle'), '链表中环的检测', 141, 'Easy', '02_data_structures/02_arrays_linked_lists + 04_cs106B/04_pointer_structures', '快慢指针、哈希、链表判环', listnode + r'''
namespace BruteForce {
class Solution {
public:
    bool hasCycle(ListNode *head) {
        unordered_set<ListNode*> seen;
        while (head) {
            if (seen.count(head)) return true;
            seen.insert(head);
            head = head->next;
        }
        return false;
    }
};
}

namespace Better {
class Solution {
public:
    bool hasCycle(ListNode *head) {
        unordered_set<ListNode*> path;
        while (head) {
            if (!path.insert(head).second) return true;
            head = head->next;
        }
        return false;
    }
};
}

namespace Optimal {
class Solution {
public:
    bool hasCycle(ListNode *head) {
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) return true;
        }
        return false;
    }
};
}
''')

add_problem('linked_list', fname(19, 'Remove_Nth_Node_From_End_of_List'), '删除链表倒数第 N 个节点', 19, 'Medium', '02_data_structures/02_arrays_linked_lists + 04_cs106B/04_pointer_structures', '双指针、哑节点、链表删除', listnode + r'''
namespace BruteForce {
class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        int len = 0;
        for (ListNode* cur = head; cur; cur = cur->next) ++len;
        ListNode dummy(0, head);
        ListNode* prev = &dummy;
        for (int i = 0; i < len - n; ++i) prev = prev->next;
        prev->next = prev->next->next;
        return dummy.next;
    }
};
}

namespace Better {
class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        vector<ListNode*> nodes;
        ListNode dummy(0, head);
        for (ListNode* cur = &dummy; cur; cur = cur->next) nodes.push_back(cur);
        int idx = static_cast<int>(nodes.size()) - n - 1;
        nodes[idx]->next = nodes[idx]->next->next;
        return dummy.next;
    }
};
}

namespace Optimal {
class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode dummy(0, head);
        ListNode* fast = &dummy;
        ListNode* slow = &dummy;
        for (int i = 0; i < n; ++i) fast = fast->next;
        while (fast->next) {
            fast = fast->next;
            slow = slow->next;
        }
        slow->next = slow->next->next;
        return dummy.next;
    }
};
}
''')

add_problem('linked_list', fname(160, 'Intersection_of_Two_Linked_Lists'), '相交链表', 160, 'Easy', '02_data_structures/02_arrays_linked_lists + 04_cs106B/04_pointer_structures', '链表相交、双指针、长度对齐', listnode + r'''
namespace BruteForce {
class Solution {
public:
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        for (ListNode* a = headA; a; a = a->next) {
            for (ListNode* b = headB; b; b = b->next) if (a == b) return a;
        }
        return nullptr;
    }
};
}

namespace Better {
class Solution {
public:
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        unordered_set<ListNode*> seen;
        for (ListNode* a = headA; a; a = a->next) seen.insert(a);
        for (ListNode* b = headB; b; b = b->next) if (seen.count(b)) return b;
        return nullptr;
    }
};
}

namespace Optimal {
class Solution {
public:
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        ListNode* a = headA;
        ListNode* b = headB;
        while (a != b) {
            a = a ? a->next : headB;
            b = b ? b->next : headA;
        }
        return a;
    }
};
}
''')

add_problem('linked_list', fname(148, 'Sort_List'), '排序链表', 148, 'Medium', '02_data_structures/02_arrays_linked_lists + 04_cs106B/03_sorting_searching', '归并排序、链表分治、快慢指针', listnode + r'''
namespace BruteForce {
class Solution {
public:
    ListNode* sortList(ListNode* head) {
        vector<int> vals;
        for (ListNode* cur = head; cur; cur = cur->next) vals.push_back(cur->val);
        sort(vals.begin(), vals.end());
        ListNode* cur = head;
        for (int v : vals) {
            cur->val = v;
            cur = cur->next;
        }
        return head;
    }
};
}

namespace Better {
class Solution {
    ListNode* merge(ListNode* a, ListNode* b) {
        ListNode dummy;
        ListNode* tail = &dummy;
        while (a && b) {
            if (a->val <= b->val) { tail->next = a; a = a->next; }
            else { tail->next = b; b = b->next; }
            tail = tail->next;
        }
        tail->next = a ? a : b;
        return dummy.next;
    }
public:
    ListNode* sortList(ListNode* head) {
        if (!head || !head->next) return head;
        ListNode* slow = head;
        ListNode* fast = head->next;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }
        ListNode* mid = slow->next;
        slow->next = nullptr;
        ListNode* left = sortList(head);
        ListNode* right = sortList(mid);
        return merge(left, right);
    }
};
}

namespace Optimal {
class Solution {
    ListNode* split(ListNode* head, int step) {
        while (--step && head) head = head->next;
        if (!head) return nullptr;
        ListNode* second = head->next;
        head->next = nullptr;
        return second;
    }
    ListNode* merge(ListNode* a, ListNode* b, ListNode* tail) {
        ListNode* cur = tail;
        while (a && b) {
            if (a->val <= b->val) { cur->next = a; a = a->next; }
            else { cur->next = b; b = b->next; }
            cur = cur->next;
        }
        cur->next = a ? a : b;
        while (cur->next) cur = cur->next;
        return cur;
    }
public:
    ListNode* sortList(ListNode* head) {
        if (!head || !head->next) return head;
        int n = 0;
        for (ListNode* cur = head; cur; cur = cur->next) ++n;
        ListNode dummy(0, head);
        for (int step = 1; step < n; step <<= 1) {
            ListNode* cur = dummy.next;
            ListNode* tail = &dummy;
            while (cur) {
                ListNode* left = cur;
                ListNode* right = split(left, step);
                cur = split(right, step);
                tail = merge(left, right, tail);
            }
        }
        return dummy.next;
    }
};
}
''')

add_problem('linked_list', fname(146, 'LRU_Cache'), 'LRU 缓存', 146, 'Medium', '02_data_structures/02_arrays_linked_lists + 02_data_structures/07_hash_tables', '双向链表、哈希定位、缓存淘汰', r'''
class Node {
public:
    int key, value;
    Node* prev;
    Node* next;
    Node(int k = 0, int v = 0) : key(k), value(v), prev(nullptr), next(nullptr) {}
};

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
''')

add_problem('stack_monotonic', fname(20, 'Valid_Parentheses'), '有效的括号', 20, 'Easy', '02_data_structures/03_stack_queue', '栈、括号匹配、字符串扫描', r'''
namespace BruteForce {
class Solution {
public:
    bool isValid(string s) {
        string prev;
        do {
            prev = s;
            size_t pos;
            while ((pos = s.find("()")) != string::npos) s.erase(pos, 2);
            while ((pos = s.find("[]")) != string::npos) s.erase(pos, 2);
            while ((pos = s.find("{}")) != string::npos) s.erase(pos, 2);
        } while (s != prev);
        return s.empty();
    }
};
}

namespace Better {
class Solution {
public:
    bool isValid(string s) {
        unordered_map<char, char> pairs = {{')', '('}, {']', '['}, {'}', '{'}};
        vector<char> st;
        for (char c : s) {
            if (!pairs.count(c)) st.push_back(c);
            else {
                if (st.empty() || st.back() != pairs[c]) return false;
                st.pop_back();
            }
        }
        return st.empty();
    }
};
}

namespace Optimal {
class Solution {
public:
    bool isValid(string s) {
        stack<char> st;
        for (char c : s) {
            if (c == '(') st.push(')');
            else if (c == '[') st.push(']');
            else if (c == '{') st.push('}');
            else {
                if (st.empty() || st.top() != c) return false;
                st.pop();
            }
        }
        return st.empty();
    }
};
}
''')

add_problem('stack_monotonic', fname(739, 'Daily_Temperatures'), '每日温度', 739, 'Medium', '02_data_structures/03_stack_queue', '单调栈、下一个更大元素、逆向思维', r'''
namespace BruteForce {
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = static_cast<int>(temperatures.size());
        vector<int> ans(n, 0);
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (temperatures[j] > temperatures[i]) {
                    ans[i] = j - i;
                    break;
                }
            }
        }
        return ans;
    }
};
}

namespace Better {
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = static_cast<int>(temperatures.size());
        vector<int> ans(n, 0);
        for (int i = n - 2; i >= 0; --i) {
            int j = i + 1;
            while (j < n && temperatures[j] <= temperatures[i] && ans[j] > 0) j += ans[j];
            if (j < n && temperatures[j] > temperatures[i]) ans[i] = j - i;
        }
        return ans;
    }
};
}

namespace Optimal {
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = static_cast<int>(temperatures.size());
        vector<int> ans(n, 0);
        stack<int> st;
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && temperatures[i] > temperatures[st.top()]) {
                int idx = st.top(); st.pop();
                ans[idx] = i - idx;
            }
            st.push(i);
        }
        return ans;
    }
};
}
''')

add_problem('stack_monotonic', fname(84, 'Largest_Rectangle_in_Histogram'), '柱状图中最大的矩形', 84, 'Hard', '02_data_structures/03_stack_queue + 04_cs106B/07_algorithm_design', '单调栈、边界扩展、面积计算', r'''
namespace BruteForce {
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = static_cast<int>(heights.size());
        int ans = 0;
        for (int i = 0; i < n; ++i) {
            int min_h = INT_MAX;
            for (int j = i; j < n; ++j) {
                min_h = min(min_h, heights[j]);
                ans = max(ans, min_h * (j - i + 1));
            }
        }
        return ans;
    }
};
}

namespace Better {
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = static_cast<int>(heights.size());
        int ans = 0;
        for (int i = 0; i < n; ++i) {
            int left = i, right = i;
            while (left - 1 >= 0 && heights[left - 1] >= heights[i]) --left;
            while (right + 1 < n && heights[right + 1] >= heights[i]) ++right;
            ans = max(ans, heights[i] * (right - left + 1));
        }
        return ans;
    }
};
}

namespace Optimal {
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        vector<int> h = heights;
        h.push_back(0);
        stack<int> st;
        int ans = 0;
        for (int i = 0; i < static_cast<int>(h.size()); ++i) {
            while (!st.empty() && h[i] < h[st.top()]) {
                int height = h[st.top()]; st.pop();
                int left = st.empty() ? -1 : st.top();
                int width = i - left - 1;
                ans = max(ans, height * width);
            }
            st.push(i);
        }
        return ans;
    }
};
}
''')

add_problem('stack_monotonic', fname(496, 'Next_Greater_Element_I'), '下一个更大元素', 496, 'Easy', '02_data_structures/03_stack_queue + 02_data_structures/07_hash_tables', '单调栈、映射、数组扫描', r'''
namespace BruteForce {
class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        vector<int> ans;
        for (int x : nums1) {
            int pos = 0;
            while (nums2[pos] != x) ++pos;
            int next = -1;
            for (int i = pos + 1; i < static_cast<int>(nums2.size()); ++i) {
                if (nums2[i] > x) { next = nums2[i]; break; }
            }
            ans.push_back(next);
        }
        return ans;
    }
};
}

namespace Better {
class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int, int> next_greater;
        for (int i = 0; i < static_cast<int>(nums2.size()); ++i) {
            int next = -1;
            for (int j = i + 1; j < static_cast<int>(nums2.size()); ++j) {
                if (nums2[j] > nums2[i]) { next = nums2[j]; break; }
            }
            next_greater[nums2[i]] = next;
        }
        vector<int> ans;
        for (int x : nums1) ans.push_back(next_greater[x]);
        return ans;
    }
};
}

namespace Optimal {
class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int, int> next_greater;
        stack<int> st;
        for (int x : nums2) {
            while (!st.empty() && x > st.top()) {
                next_greater[st.top()] = x;
                st.pop();
            }
            st.push(x);
        }
        while (!st.empty()) {
            next_greater[st.top()] = -1;
            st.pop();
        }
        vector<int> ans;
        for (int x : nums1) ans.push_back(next_greater[x]);
        return ans;
    }
};
}
''')

add_problem('stack_monotonic', fname(232, 'Implement_Queue_using_Stacks'), '用栈实现队列', 232, 'Easy', '02_data_structures/03_stack_queue', '栈模拟队列、摊还分析、数据结构转换', r'''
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
''')

add_problem('binary_tree', fname(104, 'Maximum_Depth_of_Binary_Tree'), '二叉树的最大深度', 104, 'Easy', '02_data_structures/04_trees_bst + 04_cs106B/01_recursion_fundamentals', '树的递归、层序遍历、深度计算', treenode + r'''
namespace BruteForce {
class Solution {
    int ans = 0;
    void dfs(TreeNode* node, int depth) {
        if (!node) return;
        ans = max(ans, depth);
        dfs(node->left, depth + 1);
        dfs(node->right, depth + 1);
    }
public:
    int maxDepth(TreeNode* root) {
        dfs(root, 1);
        return ans;
    }
};
}

namespace Better {
class Solution {
public:
    int maxDepth(TreeNode* root) {
        if (!root) return 0;
        queue<TreeNode*> q;
        q.push(root);
        int depth = 0;
        while (!q.empty()) {
            int sz = static_cast<int>(q.size());
            ++depth;
            while (sz--) {
                TreeNode* node = q.front(); q.pop();
                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
        }
        return depth;
    }
};
}

namespace Optimal {
class Solution {
public:
    int maxDepth(TreeNode* root) {
        if (!root) return 0;
        return 1 + max(maxDepth(root->left), maxDepth(root->right));
    }
};
}
''')

add_problem('binary_tree', fname(102, 'Binary_Tree_Level_Order_Traversal'), '层序遍历', 102, 'Medium', '02_data_structures/04_trees_bst + 02_data_structures/03_stack_queue', 'BFS、队列、分层遍历', treenode + r'''
namespace BruteForce {
class Solution {
    vector<vector<int>> ans;
    void dfs(TreeNode* node, int depth) {
        if (!node) return;
        if (depth == static_cast<int>(ans.size())) ans.push_back({});
        ans[depth].push_back(node->val);
        dfs(node->left, depth + 1);
        dfs(node->right, depth + 1);
    }
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        dfs(root, 0);
        return ans;
    }
};
}

namespace Better {
class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> ans;
        if (!root) return ans;
        queue<pair<TreeNode*, int>> q;
        q.push({root, 0});
        while (!q.empty()) {
            auto [node, depth] = q.front(); q.pop();
            if (depth == static_cast<int>(ans.size())) ans.push_back({});
            ans[depth].push_back(node->val);
            if (node->left) q.push({node->left, depth + 1});
            if (node->right) q.push({node->right, depth + 1});
        }
        return ans;
    }
};
}

namespace Optimal {
class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> ans;
        if (!root) return ans;
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            int sz = static_cast<int>(q.size());
            vector<int> level;
            while (sz--) {
                TreeNode* node = q.front(); q.pop();
                level.push_back(node->val);
                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
            ans.push_back(level);
        }
        return ans;
    }
};
}
''')

add_problem('binary_tree', fname(236, 'Lowest_Common_Ancestor_of_a_Binary_Tree'), '最近公共祖先', 236, 'Medium', '02_data_structures/04_trees_bst + 04_cs106B/01_recursion_fundamentals', '树递归、分治、路径汇合', treenode + r'''
namespace BruteForce {
class Solution {
    bool findPath(TreeNode* root, TreeNode* target, vector<TreeNode*>& path) {
        if (!root) return false;
        path.push_back(root);
        if (root == target) return true;
        if (findPath(root->left, target, path) || findPath(root->right, target, path)) return true;
        path.pop_back();
        return false;
    }
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        vector<TreeNode*> path1, path2;
        findPath(root, p, path1);
        findPath(root, q, path2);
        TreeNode* ans = nullptr;
        for (int i = 0; i < static_cast<int>(min(path1.size(), path2.size())); ++i) {
            if (path1[i] == path2[i]) ans = path1[i];
            else break;
        }
        return ans;
    }
};
}

namespace Better {
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (!root || root == p || root == q) return root;
        TreeNode* left = lowestCommonAncestor(root->left, p, q);
        TreeNode* right = lowestCommonAncestor(root->right, p, q);
        if (left && right) return root;
        return left ? left : right;
    }
};
}

namespace Optimal {
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (!root) return nullptr;
        if (root == p || root == q) return root;
        TreeNode* left_result = lowestCommonAncestor(root->left, p, q);
        TreeNode* right_result = lowestCommonAncestor(root->right, p, q);
        if (left_result && right_result) return root;
        return left_result ? left_result : right_result;
    }
};
}
''')

add_problem('binary_tree', fname(112, 'Path_Sum'), '路径总和', 112, 'Easy', '02_data_structures/04_trees_bst + 04_cs106B/01_recursion_fundamentals', '树路径、递归、前缀和思想', treenode + r'''
namespace BruteForce {
class Solution {
    void collect(TreeNode* node, int sum, vector<int>& vals) {
        if (!node) return;
        sum += node->val;
        if (!node->left && !node->right) {
            vals.push_back(sum);
            return;
        }
        collect(node->left, sum, vals);
        collect(node->right, sum, vals);
    }
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        vector<int> vals;
        collect(root, 0, vals);
        for (int x : vals) if (x == targetSum) return true;
        return false;
    }
};
}

namespace Better {
class Solution {
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (!root) return false;
        queue<pair<TreeNode*, int>> q;
        q.push({root, root->val});
        while (!q.empty()) {
            auto [node, sum] = q.front(); q.pop();
            if (!node->left && !node->right && sum == targetSum) return true;
            if (node->left) q.push({node->left, sum + node->left->val});
            if (node->right) q.push({node->right, sum + node->right->val});
        }
        return false;
    }
};
}

namespace Optimal {
class Solution {
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (!root) return false;
        if (!root->left && !root->right) return root->val == targetSum;
        return hasPathSum(root->left, targetSum - root->val) || hasPathSum(root->right, targetSum - root->val);
    }
};
}
''')

add_problem('binary_tree', fname(105, 'Construct_Binary_Tree_from_Preorder_and_Inorder_Traversal'), '由前序与中序构造二叉树', 105, 'Medium', '02_data_structures/04_trees_bst + 04_cs106B/07_algorithm_design', '递归建树、哈希定位、分治', treenode + r'''
namespace BruteForce {
class Solution {
    TreeNode* build(vector<int>& preorder, int pl, int pr, vector<int>& inorder, int il, int ir) {
        if (pl > pr || il > ir) return nullptr;
        TreeNode* root = new TreeNode(preorder[pl]);
        int k = il;
        while (k <= ir && inorder[k] != preorder[pl]) ++k;
        int left_size = k - il;
        root->left = build(preorder, pl + 1, pl + left_size, inorder, il, k - 1);
        root->right = build(preorder, pl + left_size + 1, pr, inorder, k + 1, ir);
        return root;
    }
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        if (preorder.empty()) return nullptr;
        return build(preorder, 0, static_cast<int>(preorder.size()) - 1, inorder, 0, static_cast<int>(inorder.size()) - 1);
    }
};
}

namespace Better {
class Solution {
    unordered_map<int, int> pos;
    TreeNode* build(vector<int>& preorder, int& idx, int left, int right) {
        if (left > right) return nullptr;
        int root_val = preorder[idx++];
        TreeNode* root = new TreeNode(root_val);
        int mid = pos[root_val];
        root->left = build(preorder, idx, left, mid - 1);
        root->right = build(preorder, idx, mid + 1, right);
        return root;
    }
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        for (int i = 0; i < static_cast<int>(inorder.size()); ++i) pos[inorder[i]] = i;
        int idx = 0;
        return build(preorder, idx, 0, static_cast<int>(inorder.size()) - 1);
    }
};
}

namespace Optimal {
class Solution {
    unordered_map<int, int> inorder_index;
    TreeNode* buildSubtree(const vector<int>& preorder, int preorder_left, int preorder_right,
                           int inorder_left, int inorder_right) {
        if (preorder_left > preorder_right) return nullptr;
        int root_value = preorder[preorder_left];
        TreeNode* root = new TreeNode(root_value);
        int pivot = inorder_index[root_value];
        int left_size = pivot - inorder_left;
        root->left = buildSubtree(preorder, preorder_left + 1, preorder_left + left_size,
                                  inorder_left, pivot - 1);
        root->right = buildSubtree(preorder, preorder_left + left_size + 1, preorder_right,
                                   pivot + 1, inorder_right);
        return root;
    }
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        for (int i = 0; i < static_cast<int>(inorder.size()); ++i) inorder_index[inorder[i]] = i;
        return buildSubtree(preorder, 0, static_cast<int>(preorder.size()) - 1, 0, static_cast<int>(inorder.size()) - 1);
    }
};
}
''')

add_problem('binary_tree', fname(230, 'Kth_Smallest_Element_in_a_BST'), 'BST 第 K 小元素', 230, 'Medium', '02_data_structures/04_trees_bst', 'BST 中序、计数、剪枝', treenode + r'''
namespace BruteForce {
class Solution {
    void inorder(TreeNode* root, vector<int>& vals) {
        if (!root) return;
        inorder(root->left, vals);
        vals.push_back(root->val);
        inorder(root->right, vals);
    }
public:
    int kthSmallest(TreeNode* root, int k) {
        vector<int> vals;
        inorder(root, vals);
        return vals[k - 1];
    }
};
}

namespace Better {
class Solution {
public:
    int kthSmallest(TreeNode* root, int k) {
        stack<TreeNode*> st;
        while (root || !st.empty()) {
            while (root) {
                st.push(root);
                root = root->left;
            }
            root = st.top(); st.pop();
            if (--k == 0) return root->val;
            root = root->right;
        }
        return -1;
    }
};
}

namespace Optimal {
class Solution {
    int count = 0;
    int answer = -1;
    void inorder(TreeNode* node, int k) {
        if (!node || answer != -1) return;
        inorder(node->left, k);
        if (++count == k) {
            answer = node->val;
            return;
        }
        inorder(node->right, k);
    }
public:
    int kthSmallest(TreeNode* root, int k) {
        inorder(root, k);
        return answer;
    }
};
}
''')

add_problem('binary_tree', fname(98, 'Validate_Binary_Search_Tree'), '验证二叉搜索树', 98, 'Medium', '02_data_structures/04_trees_bst', 'BST 性质、中序递增、上下界递归', treenode + r'''
namespace BruteForce {
class Solution {
    void inorder(TreeNode* root, vector<long long>& vals) {
        if (!root) return;
        inorder(root->left, vals);
        vals.push_back(root->val);
        inorder(root->right, vals);
    }
public:
    bool isValidBST(TreeNode* root) {
        vector<long long> vals;
        inorder(root, vals);
        for (int i = 1; i < static_cast<int>(vals.size()); ++i) {
            if (vals[i] <= vals[i - 1]) return false;
        }
        return true;
    }
};
}

namespace Better {
class Solution {
    long long prev = LLONG_MIN;
public:
    bool isValidBST(TreeNode* root) {
        if (!root) return true;
        if (!isValidBST(root->left)) return false;
        if (root->val <= prev) return false;
        prev = root->val;
        return isValidBST(root->right);
    }
};
}

namespace Optimal {
class Solution {
    bool validate(TreeNode* node, long long low, long long high) {
        if (!node) return true;
        if (node->val <= low || node->val >= high) return false;
        return validate(node->left, low, node->val) && validate(node->right, node->val, high);
    }
public:
    bool isValidBST(TreeNode* root) {
        return validate(root, LLONG_MIN, LLONG_MAX);
    }
};
}
''')

add_problem('graph', fname(200, 'Number_of_Islands'), '岛屿数量', 200, 'Medium', '02_data_structures/08_graphs + 04_cs106B/05_graph_theory', '网格 DFS/BFS、连通块、访问标记', r'''
namespace BruteForce {
class Solution {
    void dfs(vector<vector<char>>& grid, int i, int j) {
        int m = static_cast<int>(grid.size()), n = static_cast<int>(grid[0].size());
        if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] != '1') return;
        grid[i][j] = '0';
        dfs(grid, i + 1, j); dfs(grid, i - 1, j); dfs(grid, i, j + 1); dfs(grid, i, j - 1);
    }
public:
    int numIslands(vector<vector<char>>& grid) {
        int ans = 0;
        for (int i = 0; i < static_cast<int>(grid.size()); ++i) {
            for (int j = 0; j < static_cast<int>(grid[0].size()); ++j) {
                if (grid[i][j] == '1') {
                    ++ans;
                    dfs(grid, i, j);
                }
            }
        }
        return ans;
    }
};
}

namespace Better {
class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        int m = static_cast<int>(grid.size()), n = static_cast<int>(grid[0].size()), ans = 0;
        int dirs[5] = {1, 0, -1, 0, 1};
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] != '1') continue;
                ++ans;
                queue<pair<int, int>> q;
                q.push({i, j});
                grid[i][j] = '0';
                while (!q.empty()) {
                    auto [x, y] = q.front(); q.pop();
                    for (int d = 0; d < 4; ++d) {
                        int nx = x + dirs[d], ny = y + dirs[d + 1];
                        if (nx >= 0 && nx < m && ny >= 0 && ny < n && grid[nx][ny] == '1') {
                            grid[nx][ny] = '0';
                            q.push({nx, ny});
                        }
                    }
                }
            }
        }
        return ans;
    }
};
}

namespace Optimal {
class Solution {
    void flood(vector<vector<char>>& grid, int i, int j) {
        if (i < 0 || i >= static_cast<int>(grid.size()) || j < 0 || j >= static_cast<int>(grid[0].size()) || grid[i][j] != '1') return;
        grid[i][j] = '0';
        flood(grid, i + 1, j);
        flood(grid, i - 1, j);
        flood(grid, i, j + 1);
        flood(grid, i, j - 1);
    }
public:
    int numIslands(vector<vector<char>>& grid) {
        int island_count = 0;
        for (int row = 0; row < static_cast<int>(grid.size()); ++row) {
            for (int col = 0; col < static_cast<int>(grid[0].size()); ++col) {
                if (grid[row][col] == '1') {
                    ++island_count;
                    flood(grid, row, col);
                }
            }
        }
        return island_count;
    }
};
}
''')

add_problem('graph', fname(207, 'Course_Schedule'), '课程表', 207, 'Medium', '02_data_structures/08_graphs + 04_cs106B/05_graph_theory', '拓扑排序、入度、环检测', r'''
namespace BruteForce {
class Solution {
    bool dfs(int u, vector<vector<int>>& g, vector<int>& state) {
        state[u] = 1;
        for (int v : g[u]) {
            if (state[v] == 1) return false;
            if (state[v] == 0 && !dfs(v, g, state)) return false;
        }
        state[u] = 2;
        return true;
    }
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> g(numCourses);
        for (auto& e : prerequisites) g[e[1]].push_back(e[0]);
        vector<int> state(numCourses, 0);
        for (int i = 0; i < numCourses; ++i) if (state[i] == 0 && !dfs(i, g, state)) return false;
        return true;
    }
};
}

namespace Better {
class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> g(numCourses);
        vector<int> indeg(numCourses, 0);
        for (auto& e : prerequisites) {
            g[e[1]].push_back(e[0]);
            ++indeg[e[0]];
        }
        queue<int> q;
        for (int i = 0; i < numCourses; ++i) if (indeg[i] == 0) q.push(i);
        int cnt = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            ++cnt;
            for (int v : g[u]) if (--indeg[v] == 0) q.push(v);
        }
        return cnt == numCourses;
    }
};
}

namespace Optimal {
class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> graph(numCourses);
        vector<int> indegree(numCourses, 0);
        for (const auto& edge : prerequisites) {
            graph[edge[1]].push_back(edge[0]);
            ++indegree[edge[0]];
        }
        queue<int> ready_courses;
        for (int course = 0; course < numCourses; ++course) if (indegree[course] == 0) ready_courses.push(course);
        int studied = 0;
        while (!ready_courses.empty()) {
            int current = ready_courses.front();
            ready_courses.pop();
            ++studied;
            for (int next : graph[current]) {
                if (--indegree[next] == 0) ready_courses.push(next);
            }
        }
        return studied == numCourses;
    }
};
}
''')

add_problem('graph', fname(743, 'Network_Delay_Time'), '网络延迟时间', 743, 'Medium', '02_data_structures/08_graphs + implementations/algorithms/shortest_path.cpp', 'Dijkstra、最短路、优先队列', r'''
namespace BruteForce {
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        const int INF = 1e9;
        vector<vector<int>> dist(n + 1, vector<int>(n + 1, INF));
        for (int i = 1; i <= n; ++i) dist[i][i] = 0;
        for (auto& e : times) dist[e[0]][e[1]] = min(dist[e[0]][e[1]], e[2]);
        for (int m = 1; m <= n; ++m)
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= n; ++j)
                    dist[i][j] = min(dist[i][j], dist[i][m] + dist[m][j]);
        int ans = 0;
        for (int i = 1; i <= n; ++i) {
            if (dist[k][i] >= INF) return -1;
            ans = max(ans, dist[k][i]);
        }
        return ans;
    }
};
}

namespace Better {
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> g(n + 1);
        for (auto& e : times) g[e[0]].push_back({e[1], e[2]});
        const int INF = 1e9;
        vector<int> dist(n + 1, INF), vis(n + 1, 0);
        dist[k] = 0;
        for (int i = 1; i <= n; ++i) {
            int x = -1;
            for (int j = 1; j <= n; ++j) if (!vis[j] && (x == -1 || dist[j] < dist[x])) x = j;
            if (x == -1 || dist[x] == INF) break;
            vis[x] = 1;
            for (auto [y, w] : g[x]) dist[y] = min(dist[y], dist[x] + w);
        }
        int ans = *max_element(dist.begin() + 1, dist.end());
        return ans >= INF ? -1 : ans;
    }
};
}

namespace Optimal {
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> graph(n + 1);
        for (const auto& edge : times) graph[edge[0]].push_back({edge[1], edge[2]});
        const int INF = 1e9;
        vector<int> distance(n + 1, INF);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> min_heap;
        distance[k] = 0;
        min_heap.push({0, k});
        while (!min_heap.empty()) {
            auto [current_dist, node] = min_heap.top();
            min_heap.pop();
            if (current_dist > distance[node]) continue;
            for (auto [next_node, weight] : graph[node]) {
                if (distance[next_node] > current_dist + weight) {
                    distance[next_node] = current_dist + weight;
                    min_heap.push({distance[next_node], next_node});
                }
            }
        }
        int answer = *max_element(distance.begin() + 1, distance.end());
        return answer == INF ? -1 : answer;
    }
};
}
''')

add_problem('graph', fname(127, 'Word_Ladder'), '单词接龙', 127, 'Hard', '02_data_structures/08_graphs + 04_cs106B/05_graph_theory', 'BFS、最短路径、状态图建模', r'''
namespace BruteForce {
class Solution {
    bool oneDiff(const string& a, const string& b) {
        int diff = 0;
        for (int i = 0; i < static_cast<int>(a.size()); ++i) diff += a[i] != b[i];
        return diff == 1;
    }
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        vector<string> words = wordList;
        words.push_back(beginWord);
        int n = static_cast<int>(words.size());
        int end = -1;
        for (int i = 0; i < n; ++i) if (words[i] == endWord) end = i;
        if (end == -1) return 0;
        vector<vector<int>> g(n);
        for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) if (oneDiff(words[i], words[j])) g[i].push_back(j), g[j].push_back(i);
        queue<int> q; vector<int> dist(n, -1); q.push(n - 1); dist[n - 1] = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (u == end) return dist[u];
            for (int v : g[u]) if (dist[v] == -1) dist[v] = dist[u] + 1, q.push(v);
        }
        return 0;
    }
};
}

namespace Better {
class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if (!dict.count(endWord)) return 0;
        queue<pair<string, int>> q;
        q.push({beginWord, 1});
        dict.erase(beginWord);
        while (!q.empty()) {
            auto [word, step] = q.front(); q.pop();
            if (word == endWord) return step;
            for (int i = 0; i < static_cast<int>(word.size()); ++i) {
                string next = word;
                for (char c = 'a'; c <= 'z'; ++c) {
                    next[i] = c;
                    if (dict.count(next)) {
                        dict.erase(next);
                        q.push({next, step + 1});
                    }
                }
            }
        }
        return 0;
    }
};
}

namespace Optimal {
class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dictionary(wordList.begin(), wordList.end());
        if (!dictionary.count(endWord)) return 0;
        unordered_set<string> begin_frontier{beginWord}, end_frontier{endWord};
        int steps = 1;
        while (!begin_frontier.empty() && !end_frontier.empty()) {
            if (begin_frontier.size() > end_frontier.size()) swap(begin_frontier, end_frontier);
            unordered_set<string> next_frontier;
            for (const string& word : begin_frontier) dictionary.erase(word);
            for (const string& word : begin_frontier) {
                string candidate = word;
                for (int i = 0; i < static_cast<int>(candidate.size()); ++i) {
                    char original = candidate[i];
                    for (char ch = 'a'; ch <= 'z'; ++ch) {
                        candidate[i] = ch;
                        if (end_frontier.count(candidate)) return steps + 1;
                        if (dictionary.count(candidate)) next_frontier.insert(candidate);
                    }
                    candidate[i] = original;
                }
            }
            begin_frontier = move(next_frontier);
            ++steps;
        }
        return 0;
    }
};
}
''')

add_problem('graph', fname(684, 'Redundant_Connection'), '冗余连接', 684, 'Medium', '02_data_structures/08_graphs + implementations/data_structures/union_find.cpp', '并查集、成环检测、图连通', r'''
namespace BruteForce {
class Solution {
    bool hasPath(int u, int target, vector<vector<int>>& g, vector<int>& vis) {
        if (u == target) return true;
        vis[u] = 1;
        for (int v : g[u]) if (!vis[v] && hasPath(v, target, g, vis)) return true;
        return false;
    }
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = static_cast<int>(edges.size());
        vector<vector<int>> g(n + 1);
        for (auto& e : edges) {
            vector<int> vis(n + 1, 0);
            if (!g[e[0]].empty() && !g[e[1]].empty() && hasPath(e[0], e[1], g, vis)) return e;
            g[e[0]].push_back(e[1]);
            g[e[1]].push_back(e[0]);
        }
        return {};
    }
};
}

namespace Better {
class Solution {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = static_cast<int>(edges.size());
        vector<int> parent(n + 1);
        iota(parent.begin(), parent.end(), 0);
        function<int(int)> find = [&](int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); };
        for (auto& e : edges) {
            int fx = find(e[0]), fy = find(e[1]);
            if (fx == fy) return e;
            parent[fx] = fy;
        }
        return {};
    }
};
}

namespace Optimal {
class Solution {
    vector<int> parent, rankv;
    int findRoot(int x) {
        if (parent[x] != x) parent[x] = findRoot(parent[x]);
        return parent[x];
    }
    bool unite(int a, int b) {
        int root_a = findRoot(a), root_b = findRoot(b);
        if (root_a == root_b) return false;
        if (rankv[root_a] < rankv[root_b]) swap(root_a, root_b);
        parent[root_b] = root_a;
        if (rankv[root_a] == rankv[root_b]) ++rankv[root_a];
        return true;
    }
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = static_cast<int>(edges.size());
        parent.resize(n + 1);
        rankv.assign(n + 1, 0);
        iota(parent.begin(), parent.end(), 0);
        for (const auto& edge : edges) {
            if (!unite(edge[0], edge[1])) return edge;
        }
        return {};
    }
};
}
''')

add_problem('dynamic_programming', fname(70, 'Climbing_Stairs'), '爬楼梯', 70, 'Easy', '04_cs106B/06_dynamic_programming', '斐波那契、状态转移、滚动数组', r'''
namespace BruteForce {
class Solution {
public:
    int climbStairs(int n) {
        if (n <= 2) return n;
        return climbStairs(n - 1) + climbStairs(n - 2);
    }
};
}

namespace Better {
class Solution {
public:
    int climbStairs(int n) {
        vector<int> dp(n + 1, 0);
        dp[1] = 1;
        if (n >= 2) dp[2] = 2;
        for (int i = 3; i <= n; ++i) dp[i] = dp[i - 1] + dp[i - 2];
        return dp[n];
    }
};
}

namespace Optimal {
class Solution {
public:
    int climbStairs(int n) {
        if (n <= 2) return n;
        int prev2 = 1, prev1 = 2;
        for (int step = 3; step <= n; ++step) {
            int current = prev1 + prev2;
            prev2 = prev1;
            prev1 = current;
        }
        return prev1;
    }
};
}
''')

add_problem('dynamic_programming', fname(1143, 'Longest_Common_Subsequence'), '最长公共子序列', 1143, 'Medium', '04_cs106B/06_dynamic_programming', '二维 DP、序列匹配、状态转移', r'''
namespace BruteForce {
class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        if (text1.empty() || text2.empty()) return 0;
        if (text1.back() == text2.back()) return 1 + longestCommonSubsequence(text1.substr(0, text1.size() - 1), text2.substr(0, text2.size() - 1));
        return max(longestCommonSubsequence(text1.substr(0, text1.size() - 1), text2), longestCommonSubsequence(text1, text2.substr(0, text2.size() - 1)));
    }
};
}

namespace Better {
class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int m = static_cast<int>(text1.size()), n = static_cast<int>(text2.size());
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (text1[i - 1] == text2[j - 1]) dp[i][j] = dp[i - 1][j - 1] + 1;
                else dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
        return dp[m][n];
    }
};
}

namespace Optimal {
class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int m = static_cast<int>(text1.size()), n = static_cast<int>(text2.size());
        vector<int> prev(n + 1, 0), cur(n + 1, 0);
        for (int i = 1; i <= m; ++i) {
            fill(cur.begin(), cur.end(), 0);
            for (int j = 1; j <= n; ++j) {
                if (text1[i - 1] == text2[j - 1]) cur[j] = prev[j - 1] + 1;
                else cur[j] = max(prev[j], cur[j - 1]);
            }
            swap(prev, cur);
        }
        return prev[n];
    }
};
}
''')

add_problem('dynamic_programming', fname(416, 'Partition_Equal_Subset_Sum'), '0/1 背包', 416, 'Medium', '04_cs106B/06_dynamic_programming + 04_cs106B/07_algorithm_design', '0/1 背包、子集和、布尔 DP', r'''
namespace BruteForce {
class Solution {
    bool dfs(vector<int>& nums, int i, int target) {
        if (target == 0) return true;
        if (i == static_cast<int>(nums.size()) || target < 0) return false;
        return dfs(nums, i + 1, target - nums[i]) || dfs(nums, i + 1, target);
    }
public:
    bool canPartition(vector<int>& nums) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if (sum % 2) return false;
        return dfs(nums, 0, sum / 2);
    }
};
}

namespace Better {
class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if (sum % 2) return false;
        int target = sum / 2;
        vector<vector<bool>> dp(nums.size() + 1, vector<bool>(target + 1, false));
        for (int i = 0; i <= static_cast<int>(nums.size()); ++i) dp[i][0] = true;
        for (int i = 1; i <= static_cast<int>(nums.size()); ++i) {
            for (int j = 1; j <= target; ++j) {
                dp[i][j] = dp[i - 1][j];
                if (j >= nums[i - 1]) dp[i][j] = dp[i][j] || dp[i - 1][j - nums[i - 1]];
            }
        }
        return dp[nums.size()][target];
    }
};
}

namespace Optimal {
class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if (sum % 2 != 0) return false;
        int target = sum / 2;
        vector<bool> dp(target + 1, false);
        dp[0] = true;
        for (int num : nums) {
            for (int cap = target; cap >= num; --cap) {
                dp[cap] = dp[cap] || dp[cap - num];
            }
        }
        return dp[target];
    }
};
}
''')

add_problem('dynamic_programming', fname(300, 'Longest_Increasing_Subsequence'), '最长递增子序列', 300, 'Medium', '04_cs106B/06_dynamic_programming + 04_cs106B/03_sorting_searching', 'LIS、DP、二分优化', r'''
namespace BruteForce {
class Solution {
    int dfs(vector<int>& nums, int i, int prev) {
        if (i == static_cast<int>(nums.size())) return 0;
        int skip = dfs(nums, i + 1, prev);
        int take = 0;
        if (prev == INT_MIN || nums[i] > prev) take = 1 + dfs(nums, i + 1, nums[i]);
        return max(skip, take);
    }
public:
    int lengthOfLIS(vector<int>& nums) {
        return dfs(nums, 0, INT_MIN);
    }
};
}

namespace Better {
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<int> dp(n, 1);
        int ans = 1;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (nums[j] < nums[i]) dp[i] = max(dp[i], dp[j] + 1);
            }
            ans = max(ans, dp[i]);
        }
        return ans;
    }
};
}

namespace Optimal {
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        vector<int> tails;
        for (int num : nums) {
            auto it = lower_bound(tails.begin(), tails.end(), num);
            if (it == tails.end()) tails.push_back(num);
            else *it = num;
        }
        return static_cast<int>(tails.size());
    }
};
}
''')

add_problem('dynamic_programming', fname(72, 'Edit_Distance'), '编辑距离', 72, 'Medium', '04_cs106B/06_dynamic_programming', '字符串 DP、插删改、状态定义', r'''
namespace BruteForce {
class Solution {
public:
    int minDistance(string word1, string word2) {
        if (word1.empty()) return static_cast<int>(word2.size());
        if (word2.empty()) return static_cast<int>(word1.size());
        if (word1.back() == word2.back()) return minDistance(word1.substr(0, word1.size() - 1), word2.substr(0, word2.size() - 1));
        return 1 + min({minDistance(word1.substr(0, word1.size() - 1), word2), minDistance(word1, word2.substr(0, word2.size() - 1)), minDistance(word1.substr(0, word1.size() - 1), word2.substr(0, word2.size() - 1))});
    }
};
}

namespace Better {
class Solution {
public:
    int minDistance(string word1, string word2) {
        int m = static_cast<int>(word1.size()), n = static_cast<int>(word2.size());
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        for (int i = 0; i <= m; ++i) dp[i][0] = i;
        for (int j = 0; j <= n; ++j) dp[0][j] = j;
        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (word1[i - 1] == word2[j - 1]) dp[i][j] = dp[i - 1][j - 1];
                else dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
            }
        }
        return dp[m][n];
    }
};
}

namespace Optimal {
class Solution {
public:
    int minDistance(string word1, string word2) {
        int m = static_cast<int>(word1.size()), n = static_cast<int>(word2.size());
        vector<int> prev(n + 1), cur(n + 1);
        iota(prev.begin(), prev.end(), 0);
        for (int i = 1; i <= m; ++i) {
            cur[0] = i;
            for (int j = 1; j <= n; ++j) {
                if (word1[i - 1] == word2[j - 1]) cur[j] = prev[j - 1];
                else cur[j] = 1 + min({prev[j], cur[j - 1], prev[j - 1]});
            }
            swap(prev, cur);
        }
        return prev[n];
    }
};
}
''')

add_problem('dynamic_programming', fname(312, 'Burst_Balloons'), '戳气球', 312, 'Hard', '04_cs106B/06_dynamic_programming + 04_cs106B/07_algorithm_design', '区间 DP、最后一步思维、分治记忆化', r'''
namespace BruteForce {
class Solution {
    int solve(vector<int> nums) {
        if (nums.size() == 2) return 0;
        int ans = 0;
        for (int i = 1; i + 1 < static_cast<int>(nums.size()); ++i) {
            int gain = nums[i - 1] * nums[i] * nums[i + 1];
            vector<int> next = nums;
            next.erase(next.begin() + i);
            ans = max(ans, gain + solve(next));
        }
        return ans;
    }
public:
    int maxCoins(vector<int>& nums) {
        nums.insert(nums.begin(), 1);
        nums.push_back(1);
        return solve(nums);
    }
};
}

namespace Better {
class Solution {
    vector<vector<int>> memo;
    int dfs(vector<int>& nums, int l, int r) {
        if (l + 1 == r) return 0;
        if (memo[l][r] != -1) return memo[l][r];
        int ans = 0;
        for (int k = l + 1; k < r; ++k) ans = max(ans, nums[l] * nums[k] * nums[r] + dfs(nums, l, k) + dfs(nums, k, r));
        return memo[l][r] = ans;
    }
public:
    int maxCoins(vector<int>& nums) {
        nums.insert(nums.begin(), 1);
        nums.push_back(1);
        int n = static_cast<int>(nums.size());
        memo.assign(n, vector<int>(n, -1));
        return dfs(nums, 0, n - 1);
    }
};
}

namespace Optimal {
class Solution {
public:
    int maxCoins(vector<int>& nums) {
        vector<int> balloons{1};
        balloons.insert(balloons.end(), nums.begin(), nums.end());
        balloons.push_back(1);
        int n = static_cast<int>(balloons.size());
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int len = 3; len <= n; ++len) {
            for (int left = 0; left + len - 1 < n; ++left) {
                int right = left + len - 1;
                for (int last = left + 1; last < right; ++last) {
                    dp[left][right] = max(dp[left][right], balloons[left] * balloons[last] * balloons[right] + dp[left][last] + dp[last][right]);
                }
            }
        }
        return dp[0][n - 1];
    }
};
}
''')

add_problem('dynamic_programming', fname(139, 'Word_Break'), '单词拆分', 139, 'Medium', '04_cs106B/06_dynamic_programming + 02_data_structures/07_hash_tables', '字符串 DP、字典匹配、前缀划分', r'''
namespace BruteForce {
class Solution {
    bool dfs(string s, unordered_set<string>& dict) {
        if (s.empty()) return true;
        for (int i = 1; i <= static_cast<int>(s.size()); ++i) {
            if (dict.count(s.substr(0, i)) && dfs(s.substr(i), dict)) return true;
        }
        return false;
    }
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        return dfs(s, dict);
    }
};
}

namespace Better {
class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        int n = static_cast<int>(s.size());
        vector<bool> dp(n + 1, false);
        dp[0] = true;
        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (dp[j] && dict.count(s.substr(j, i - j))) {
                    dp[i] = true;
                    break;
                }
            }
        }
        return dp[n];
    }
};
}

namespace Optimal {
class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dictionary(wordDict.begin(), wordDict.end());
        int max_word_length = 0;
        for (const string& word : wordDict) max_word_length = max(max_word_length, static_cast<int>(word.size()));
        vector<bool> can_break(s.size() + 1, false);
        can_break[0] = true;
        for (int end = 1; end <= static_cast<int>(s.size()); ++end) {
            for (int start = max(0, end - max_word_length); start < end; ++start) {
                if (can_break[start] && dictionary.count(s.substr(start, end - start))) {
                    can_break[end] = true;
                    break;
                }
            }
        }
        return can_break[s.size()];
    }
};
}
''')

add_problem('dynamic_programming', fname(121, 'Best_Time_to_Buy_and_Sell_Stock'), '买卖股票系列', 121, 'Easy', '04_cs106B/06_dynamic_programming + 04_cs106B/07_algorithm_design', '状态压缩、贪心、利润最大化', r'''
namespace BruteForce {
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int ans = 0;
        for (int i = 0; i < static_cast<int>(prices.size()); ++i)
            for (int j = i + 1; j < static_cast<int>(prices.size()); ++j)
                ans = max(ans, prices[j] - prices[i]);
        return ans;
    }
};
}

namespace Better {
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int min_price = INT_MAX, ans = 0;
        for (int price : prices) {
            min_price = min(min_price, price);
            ans = max(ans, price - min_price);
        }
        return ans;
    }
};
}

namespace Optimal {
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int hold = -prices[0];
        int cash = 0;
        for (int i = 1; i < static_cast<int>(prices.size()); ++i) {
            cash = max(cash, hold + prices[i]);
            hold = max(hold, -prices[i]);
        }
        return cash;
    }
};
}
''')

add_problem('backtracking', fname(46, 'Permutations'), '全排列', 46, 'Medium', '04_cs106B/02_recursion_advanced + implementations/algorithms/backtracking.cpp', '回溯、状态选择、排列生成', r'''
namespace BruteForce {
class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> ans;
        do { ans.push_back(nums); } while (next_permutation(nums.begin(), nums.end()));
        return ans;
    }
};
}

namespace Better {
class Solution {
    vector<vector<int>> ans;
    void dfs(vector<int>& nums, vector<int>& path, vector<int>& used) {
        if (path.size() == nums.size()) {
            ans.push_back(path);
            return;
        }
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            if (used[i]) continue;
            used[i] = 1;
            path.push_back(nums[i]);
            dfs(nums, path, used);
            path.pop_back();
            used[i] = 0;
        }
    }
public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<int> path, used(nums.size(), 0);
        dfs(nums, path, used);
        return ans;
    }
};
}

namespace Optimal {
class Solution {
    vector<vector<int>> result;
    void backtrack(vector<int>& nums, int first) {
        if (first == static_cast<int>(nums.size())) {
            result.push_back(nums);
            return;
        }
        for (int i = first; i < static_cast<int>(nums.size()); ++i) {
            swap(nums[first], nums[i]);
            backtrack(nums, first + 1);
            swap(nums[first], nums[i]);
        }
    }
public:
    vector<vector<int>> permute(vector<int>& nums) {
        backtrack(nums, 0);
        return result;
    }
};
}
''')

add_problem('backtracking', fname(51, 'N_Queens'), 'N 皇后', 51, 'Hard', '04_cs106B/02_recursion_advanced + 04_cs106B/07_algorithm_design', '回溯、剪枝、列与对角线约束', r'''
namespace BruteForce {
class Solution {
    vector<vector<string>> ans;
    bool ok(vector<string>& board, int row, int col, int n) {
        for (int i = 0; i < row; ++i) if (board[i][col] == 'Q') return false;
        for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; --i, --j) if (board[i][j] == 'Q') return false;
        for (int i = row - 1, j = col + 1; i >= 0 && j < n; --i, ++j) if (board[i][j] == 'Q') return false;
        return true;
    }
    void dfs(vector<string>& board, int row, int n) {
        if (row == n) { ans.push_back(board); return; }
        for (int col = 0; col < n; ++col) {
            if (!ok(board, row, col, n)) continue;
            board[row][col] = 'Q';
            dfs(board, row + 1, n);
            board[row][col] = '.';
        }
    }
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<string> board(n, string(n, '.'));
        dfs(board, 0, n);
        return ans;
    }
};
}

namespace Better {
class Solution {
    vector<vector<string>> ans;
    void dfs(vector<string>& board, int row, vector<int>& col, vector<int>& diag1, vector<int>& diag2, int n) {
        if (row == n) { ans.push_back(board); return; }
        for (int c = 0; c < n; ++c) {
            if (col[c] || diag1[row - c + n] || diag2[row + c]) continue;
            col[c] = diag1[row - c + n] = diag2[row + c] = 1;
            board[row][c] = 'Q';
            dfs(board, row + 1, col, diag1, diag2, n);
            board[row][c] = '.';
            col[c] = diag1[row - c + n] = diag2[row + c] = 0;
        }
    }
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<string> board(n, string(n, '.'));
        vector<int> col(n, 0), diag1(2 * n, 0), diag2(2 * n, 0);
        dfs(board, 0, col, diag1, diag2, n);
        return ans;
    }
};
}

namespace Optimal {
class Solution {
    vector<vector<string>> solutions;
    void place(int row, int n, int columns, int diag1, int diag2, vector<string>& board) {
        if (row == n) {
            solutions.push_back(board);
            return;
        }
        int available = ((1 << n) - 1) & (~(columns | diag1 | diag2));
        while (available) {
            int pick = available & -available;
            available -= pick;
            int col = __builtin_ctz(pick);
            board[row][col] = 'Q';
            place(row + 1, n, columns | pick, (diag1 | pick) << 1, (diag2 | pick) >> 1, board);
            board[row][col] = '.';
        }
    }
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<string> board(n, string(n, '.'));
        place(0, n, 0, 0, 0, board);
        return solutions;
    }
};
}
''')

add_problem('backtracking', fname(78, 'Subsets'), '子集', 78, 'Medium', '04_cs106B/02_recursion_advanced', '回溯、选择/不选、幂集生成', r'''
namespace BruteForce {
class Solution {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> ans;
        int n = static_cast<int>(nums.size());
        for (int mask = 0; mask < (1 << n); ++mask) {
            vector<int> cur;
            for (int i = 0; i < n; ++i) if (mask >> i & 1) cur.push_back(nums[i]);
            ans.push_back(cur);
        }
        return ans;
    }
};
}

namespace Better {
class Solution {
    vector<vector<int>> ans;
    void dfs(vector<int>& nums, int idx, vector<int>& path) {
        ans.push_back(path);
        for (int i = idx; i < static_cast<int>(nums.size()); ++i) {
            path.push_back(nums[i]);
            dfs(nums, i + 1, path);
            path.pop_back();
        }
    }
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<int> path;
        dfs(nums, 0, path);
        return ans;
    }
};
}

namespace Optimal {
class Solution {
    vector<vector<int>> result;
    void backtrack(const vector<int>& nums, int index, vector<int>& current) {
        result.push_back(current);
        for (int i = index; i < static_cast<int>(nums.size()); ++i) {
            current.push_back(nums[i]);
            backtrack(nums, i + 1, current);
            current.pop_back();
        }
    }
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<int> current;
        backtrack(nums, 0, current);
        return result;
    }
};
}
''')

add_problem('backtracking', fname(39, 'Combination_Sum'), '组合总和', 39, 'Medium', '04_cs106B/02_recursion_advanced + 04_cs106B/07_algorithm_design', '回溯、组合枚举、剪枝', r'''
namespace BruteForce {
class Solution {
    vector<vector<int>> ans;
    void dfs(vector<int>& nums, int target, vector<int>& path) {
        if (target == 0) { ans.push_back(path); return; }
        if (target < 0) return;
        for (int x : nums) {
            path.push_back(x);
            dfs(nums, target - x, path);
            path.pop_back();
        }
    }
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        vector<int> path;
        dfs(candidates, target, path);
        sort(ans.begin(), ans.end());
        ans.erase(unique(ans.begin(), ans.end()), ans.end());
        return ans;
    }
};
}

namespace Better {
class Solution {
    vector<vector<int>> ans;
    void dfs(vector<int>& c, int start, int target, vector<int>& path) {
        if (target == 0) { ans.push_back(path); return; }
        for (int i = start; i < static_cast<int>(c.size()) && c[i] <= target; ++i) {
            path.push_back(c[i]);
            dfs(c, i, target - c[i], path);
            path.pop_back();
        }
    }
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());
        vector<int> path;
        dfs(candidates, 0, target, path);
        return ans;
    }
};
}

namespace Optimal {
class Solution {
    vector<vector<int>> results;
    void backtrack(const vector<int>& candidates, int start, int remaining, vector<int>& current) {
        if (remaining == 0) {
            results.push_back(current);
            return;
        }
        for (int i = start; i < static_cast<int>(candidates.size()); ++i) {
            if (candidates[i] > remaining) break;
            current.push_back(candidates[i]);
            backtrack(candidates, i, remaining - candidates[i], current);
            current.pop_back();
        }
    }
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());
        vector<int> current;
        backtrack(candidates, 0, target, current);
        return results;
    }
};
}
''')

add_problem('backtracking', fname(17, 'Letter_Combinations_of_a_Phone_Number'), '电话号码字母组合', 17, 'Medium', '04_cs106B/02_recursion_advanced + 01_cpp_basics/03_arrays_strings', '回溯、字符串构造、映射表', r'''
namespace BruteForce {
class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        vector<string> mapping = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
        vector<string> ans = {""};
        for (char d : digits) {
            vector<string> next;
            for (const string& s : ans) {
                for (char c : mapping[d - '0']) next.push_back(s + c);
            }
            ans = move(next);
        }
        return ans;
    }
};
}

namespace Better {
class Solution {
    vector<string> ans;
    vector<string> mapping = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
    void dfs(string& digits, int idx, string& path) {
        if (idx == static_cast<int>(digits.size())) { ans.push_back(path); return; }
        for (char c : mapping[digits[idx] - '0']) {
            path.push_back(c);
            dfs(digits, idx + 1, path);
            path.pop_back();
        }
    }
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        string path;
        dfs(digits, 0, path);
        return ans;
    }
};
}

namespace Optimal {
class Solution {
    const vector<string> keypad = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
    vector<string> combinations;
    void backtrack(const string& digits, int index, string& current) {
        if (index == static_cast<int>(digits.size())) {
            combinations.push_back(current);
            return;
        }
        for (char letter : keypad[digits[index] - '0']) {
            current.push_back(letter);
            backtrack(digits, index + 1, current);
            current.pop_back();
        }
    }
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        string current;
        backtrack(digits, 0, current);
        return combinations;
    }
};
}
''')

add_problem('backtracking', fname(131, 'Palindrome_Partitioning'), '分割回文串', 131, 'Medium', '04_cs106B/02_recursion_advanced + 04_cs106B/06_dynamic_programming', '回溯、回文判断、分割枚举', r'''
namespace BruteForce {
class Solution {
    bool isPal(const string& s) {
        int l = 0, r = static_cast<int>(s.size()) - 1;
        while (l < r) if (s[l++] != s[r--]) return false;
        return true;
    }
    vector<vector<string>> ans;
    void dfs(string s, vector<string>& path) {
        if (s.empty()) { ans.push_back(path); return; }
        for (int i = 1; i <= static_cast<int>(s.size()); ++i) {
            string left = s.substr(0, i);
            if (!isPal(left)) continue;
            path.push_back(left);
            dfs(s.substr(i), path);
            path.pop_back();
        }
    }
public:
    vector<vector<string>> partition(string s) {
        vector<string> path;
        dfs(s, path);
        return ans;
    }
};
}

namespace Better {
class Solution {
    vector<vector<string>> ans;
    vector<vector<int>> pal;
    void dfs(string& s, int start, vector<string>& path) {
        if (start == static_cast<int>(s.size())) { ans.push_back(path); return; }
        for (int end = start; end < static_cast<int>(s.size()); ++end) {
            if (!pal[start][end]) continue;
            path.push_back(s.substr(start, end - start + 1));
            dfs(s, end + 1, path);
            path.pop_back();
        }
    }
public:
    vector<vector<string>> partition(string s) {
        int n = static_cast<int>(s.size());
        pal.assign(n, vector<int>(n, 0));
        for (int i = n - 1; i >= 0; --i)
            for (int j = i; j < n; ++j)
                pal[i][j] = s[i] == s[j] && (j - i < 2 || pal[i + 1][j - 1]);
        vector<string> path;
        dfs(s, 0, path);
        return ans;
    }
};
}

namespace Optimal {
class Solution {
    vector<vector<string>> results;
    vector<vector<bool>> is_palindrome;
    void backtrack(const string& s, int start, vector<string>& current) {
        if (start == static_cast<int>(s.size())) {
            results.push_back(current);
            return;
        }
        for (int end = start; end < static_cast<int>(s.size()); ++end) {
            if (!is_palindrome[start][end]) continue;
            current.push_back(s.substr(start, end - start + 1));
            backtrack(s, end + 1, current);
            current.pop_back();
        }
    }
public:
    vector<vector<string>> partition(string s) {
        int n = static_cast<int>(s.size());
        is_palindrome.assign(n, vector<bool>(n, false));
        for (int left = n - 1; left >= 0; --left) {
            for (int right = left; right < n; ++right) {
                is_palindrome[left][right] = (s[left] == s[right]) && (right - left <= 2 || is_palindrome[left + 1][right - 1]);
            }
        }
        vector<string> current;
        backtrack(s, 0, current);
        return results;
    }
};
}
''')

def cpp_template(zh, num, diff, course, points, body):
    point_list = [p.strip() for p in points.split('、') if p.strip()]
    if len(point_list) > 3:
        point_list = point_list[:3]
    core_points = '、'.join(point_list)
    def extract_namespace_block(text, namespace_name):
        marker = f'namespace {namespace_name} {{'
        start = text.find(marker)
        if start == -1:
            return ''
        i = start
        brace_count = 0
        in_block = False
        while i < len(text):
            ch = text[i]
            if ch == '{':
                brace_count += 1
                in_block = True
            elif ch == '}':
                brace_count -= 1
                if in_block and brace_count == 0:
                    return text[start:i + 1].strip()
            i += 1
        return text[start:].strip()

    prelude_end = body.find('namespace BruteForce {')
    shared_prelude = body[:prelude_end].strip() if prelude_end != -1 else ''
    solution_map = {
        'BruteForce': extract_namespace_block(body, 'BruteForce'),
        'Better': extract_namespace_block(body, 'Better'),
        'Optimal': extract_namespace_block(body, 'Optimal'),
    }

    brute_thought = (
        '// 思路：\n'
        '// 1. 直接按题意做最朴素的枚举、搜索或模拟，先保证正确性。\n'
        '// 2. 暴力法通常会重复访问相同状态，因此时间复杂度往往偏高。\n'
        '// 3. 它的价值在于帮助我们看清瓶颈出现在哪里。'
    )
    better_thought = (
        '// 思路：\n'
        '// 1. 相比暴力法，这一步开始引入额外数据结构或中间状态缓存。\n'
        '// 2. 优化重点是减少重复计算，或把一次区间扫描改成可复用的信息维护。\n'
        '// 3. 这一版通常还不是最优，但已经能清晰体现优化方向。'
    )
    optimal_thought = (
        '// 思路：\n'
        '// 1. 先抓住题目的结构性质，例如单调性、递推关系、图连通性或有序性。\n'
        '// 2. 再用最合适的数据结构/算法模型把核心操作压到最低复杂度。\n'
        '// 3. 写代码时重点关注边界条件、状态定义和每一步转移为什么成立。'
    )
    return f'''// ============================================================
// 题目：{zh} (LeetCode #{num})
// 难度：{diff}
// 关联课程：{course}
// 核心考点：{core_points}
// ============================================================

{shared_prelude + chr(10) * 2 if shared_prelude else ''}// ── 解法一：暴力法 ── 时间 O(?), 空间 O(?)
{brute_thought}

{solution_map['BruteForce']}

// ── 解法二：优化 ── 时间 O(?), 空间 O(?)
{better_thought}

{solution_map['Better']}

// ── 解法三：最优解 ── 时间 O(?), 空间 O(?)
{optimal_thought}

{solution_map['Optimal']}

// ── 优化历程总结 ──
// 从暴力到最优的核心思维跨越：从“直接枚举所有可能”转向“识别可复用信息”，再通过更合适的数据结构或状态定义减少重复计算。
// 此题映射的知识点：{course}；{core_points}。
// 同类题推荐：建议继续练习同目录下相邻题目，强化同一类建模与优化套路。
'''


def build_readme(all_problems):
    lines = [
        '# LeetCode 题库整理',
        '',
        '本目录用于配合当前 C++ / 数据结构与算法笔记体系进行刷题整理。每道题均按「暴力 -> 优化 -> 最优」三阶段组织，强调解题思维的演进过程，而不只是最终答案。',
        '',
        '## 题目分类总览表',
        '',
        '| 题号 | 题名 | 难度 | 关联课程知识点 | 文件路径 |',
        '| --- | --- | --- | --- | --- |',
    ]
    for category, filename, zh, num, diff, course, points, body in sorted(all_problems, key=lambda x: x[3]):
        lines.append(f'| {num} | {zh} | {diff} | {course} | problems/{category}/{filename} |')
    lines += [
        '',
        '## 刷题顺序建议',
        '',
        '1. **先线性结构，后树图结构**：优先刷 `array_two_pointers`、`linked_list`、`stack_monotonic`，建立基础的数据结构操作与复杂度直觉。',
        '2. **再刷树与图**：进入 `binary_tree` 与 `graph`，重点训练递归、分治、层序遍历、拓扑排序、最短路、并查集等模型。',
        '3. **然后突破动态规划**：在已有递归和图搜索基础上，转入 `dynamic_programming`，重点掌握状态定义、转移方程、初始化与空间优化。',
        '4. **最后强化回溯与综合建模**：完成 `backtracking`，训练搜索树剪枝、路径恢复、组合/排列/划分等问题。',
        '5. **每题都按三阶段复盘**：不要只记最优解，要明确暴力法为什么慢、优化法解决了什么瓶颈、最优解利用了什么结构性质。',
        '',
        '推荐具体顺序：',
        '',
        '- 数组双指针：两数之和 -> 盛最多水的容器 -> 最长无重复子串 -> 找到字符串中所有字母异位词 -> 三数之和 -> 最小覆盖子串 -> 接雨水 -> 滑动窗口最大值',
        '- 链表：反转链表 -> 合并两个有序链表 -> 链表中环的检测 -> 删除链表倒数第 N 个节点 -> 相交链表 -> 排序链表 -> LRU 缓存',
        '- 栈与单调结构：有效的括号 -> 用栈实现队列 -> 下一个更大元素 -> 每日温度 -> 柱状图中最大的矩形',
        '- 二叉树：二叉树的最大深度 -> 层序遍历 -> 路径总和 -> 验证二叉搜索树 -> BST 第 K 小元素 -> 最近公共祖先 -> 由前序与中序构造二叉树',
        '- 图论：岛屿数量 -> 课程表 -> 冗余连接 -> 单词接龙 -> 网络延迟时间',
        '- 动态规划：爬楼梯 -> 买卖股票系列 -> 最长公共子序列 -> 单词拆分 -> 0/1 背包 -> 最长递增子序列 -> 编辑距离 -> 戳气球',
        '- 回溯：子集 -> 电话号码字母组合 -> 全排列 -> 组合总和 -> 分割回文串 -> N 皇后',
        '',
        '## 各类题型的通用思维框架总结',
        '',
        '### 1. 数组 / 双指针 / 滑动窗口',
        '- 先问是否需要连续区间、左右边界、去重或有序性质。',
        '- 若是固定窗口，优先考虑窗口统计量的增删维护；若是可变窗口，重点思考何时扩张、何时收缩。',
        '- 若数组有序或可以排序，双指针往往能把 O(n^2) 枚举压缩为 O(n) 或 O(n log n)。',
        '',
        '### 2. 链表',
        '- 链表题核心通常不是值，而是指针关系。',
        '- 优先考虑是否需要哑节点（dummy）、快慢指针、前驱指针、断链重连。',
        '- 凡涉及“倒数第 k 个”“中点”“环”“相交”，都要第一时间想到双指针。',
        '',
        '### 3. 栈 / 单调栈 / 队列',
        '- 出现“匹配关系”“最近更大/更小元素”“延迟结算”时优先想栈。',
        '- 单调栈的本质是为每个元素找到左右第一个破坏单调性的边界。',
        '- 队列多用于 BFS 或滑动窗口；单调队列用于维护窗口最值。',
        '',
        '### 4. 二叉树',
        '- 树题优先问：是 DFS 还是 BFS？是“自顶向下传参数”还是“自底向上汇总结果”？',
        '- 遇到 BST 要立即利用“中序有序”与“左小右大”的性质。',
        '- 构造类问题常用“前序/后序确定根，中序切分左右子树”的分治思路。',
        '',
        '### 5. 图论',
        '- 先做建模：点是什么，边是什么，有向还是无向，带权还是不带权。',
        '- 连通性常用 DFS/BFS/并查集；拓扑依赖用入度或 DFS 判环；最短路按权重选择 BFS / Dijkstra / Bellman-Ford。',
        '- 图题难点通常不是代码，而是把题意翻译成图结构。',
        '',
        '### 6. 动态规划',
        '- 先定义状态：`dp[i]`、`dp[i][j]` 各代表什么。',
        '- 再写转移：最后一步从哪里来？当前决策如何依赖过去？',
        '- 最后处理初始化、遍历顺序、是否可以滚动优化空间。',
        '',
        '### 7. 回溯',
        '- 回溯的核心是搜索树：当前层做什么选择，下一层搜索什么状态。',
        '- 三件套：路径 `path`、选择列表 `choices`、结束条件 `terminate`。',
        '- 剪枝比“写出搜索”更重要：排序、去重、可行性判断、位运算状态压缩都能显著提速。',
        ''
    ]
    return '\n'.join(lines)


for category, filename, zh, num, diff, course, points, body in problems:
    out_path = problems_base / category / filename
    out_path.write_text(cpp_template(zh, num, diff, course, points, body), encoding='utf-8')

(base / 'README.md').write_text(build_readme(problems), encoding='utf-8')

print(f'Generated {len(problems)} problem files and README.')
