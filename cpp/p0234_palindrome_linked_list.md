# 234. Palindrome Linked List

原题：<https://leetcode.com/problems/palindrome-linked-list/>。判断无环单链表的值序列是否回文。节点数 1..100000，节点值 0..9，接口为 `bool Solution::isPalindrome(ListNode* head)`。按官方契约 head 非空。本实现满足 O(n) 时间、O(1) 辅助空间，并在返回前恢复原链表。

## 反转后半段并恢复

slow 和 fast 从头出发；当 fast 后面还有两个节点时，slow 前进一步、fast 前进两步。停止后 slow 是前半部分的最后一个节点：偶数长度时在两半的分界前，奇数长度时恰好位于中间节点。将 slow->next 起的后半段反转，保存反转后的头 second。

left 从原头开始，right 从 second 开始同步比较。right 长度恰为 floor(n/2)，所以它走完时所有镜像位置都已检查；奇数长度的中间值无须与另一个值比较。发现不等时只记录 false 并退出比较循环，随后仍然执行恢复，不提前返回。

单链反转维护“previous 为已处理前缀的逆序链，head 为未处理后缀”的不变量。保存下一个指针后反向当前链接，再推进即可保持不变量。末尾 previous 为整段逆序。对 second 再反转一次恢复每条原链接，将恢复结果接回 slow->next，原链表完整还原。

比较的第 k 对值分别来自原位置 k 与 n-1-k，因此全部相同等价于回文，任一不同足以拒绝。一个节点时后半段为空，不进行比较或修改，正确返回 true。

寻找中点、两次反转和比较总计 O(n) 时间。仅保存固定数量的指针和布尔变量，额外空间 O(1)，没有递归、数组副本或新节点。函数不修改节点值，也不接管节点的存储所有权。

## 验证

独立 oracle 比较原始 vector 与其逆序视图。6 个固定用例涵盖单点、奇偶回文、首对不符以及首对相同但内部不符；后者检查失败路径仍能正确恢复。

枚举长度 1..8、值域 {0,1,2} 的全部 9840 个列表。另构造 100000 节点偶数回文、同长度的首尾不等反例和 99999 节点奇数回文。每个用例调用两次，每次之后都直接核对所有原节点的 next 地址和数值与初始状态完全相同，验证 true 与 false 路径的恢复行为。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0234_palindrome_linked_list.cpp -o test_p0234
./test_p0234
```

实际运行范围与精确提交见 PR；未向 LeetCode 提交，不声明 Accepted。
