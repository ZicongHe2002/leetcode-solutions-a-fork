# 145. Binary Tree Postorder Traversal

原题：<https://leetcode.com/problems/binary-tree-postorder-traversal/>。树含 0..100 个节点，值为 -100..100。返回左子树、右子树、根的后序遍历。接口为 `vector<int> Solution::postorderTraversal(TreeNode* root)`，TreeNode 由调用方或 LeetCode 提供。本解采用迭代单栈。

## 用完成节点区分返回方向

`current` 指向下一棵尚待进入的子树，栈保存已进入但尚未输出的祖先，`lastVisited` 指向最近完成并输出的节点。

有 current 时先把它入栈，再进入左孩子。current 为空时查看栈顶：若右孩子存在且还没有完成，则进入右子树；否则输出栈顶并弹出，同时将 lastVisited 更新为该节点。空树不会进入循环，直接返回空数组。

当 current 为空且某节点位于栈顶时，它的左子树已经完整处理。若右子树存在且尚未处理，其根不可能等于 lastVisited，就应先进入右边。处理完右子树后，后序的最后输出恰为该右子树根，于是 `lastVisited==node->right` 标记整个右子树已完成；此时才能输出父节点。归纳得到所有节点都在左右子树之后输出，同时左子树总在右子树前完成。

这里比较的是节点指针，不是值；两个不同子树的根可能具有相同数值。对根 1、左 2、右 2，完成左节点不代表右节点也已完成。若不保留完成标记，每次从右边返回父节点又会重新进入同一右子树。

每个节点入栈、出栈各一次，每个右子树最多进入一次，时间 O(n)。工作栈始终是一条祖先路径，额外空间 O(h)，h 为树高；输出数组另占 O(n)。不递归，不修改节点值或左右指针。所有状态均为调用内局部变量，同一 Solution 可连续用于不同树。

## 验证

独立 oracle 广度优先收集根路径（左 L、右 R），为每条路径追加终止符 Z，再按字典序排序。因为 `L<R<Z`，同一前缀下左子树先于右子树；后代路径的下一个字符是 L/R，先于祖先的终止符 Z，所以祖先排在全部后代之后。该排序不使用生产实现的 lastVisited 状态。

穷举 0..6 节点所有形状及二元取值，共 10067 棵，重复值是覆盖重点。另有 6 个手算例、100 节点左链/右链/宽树，以及 -100/100 边界。逐节点快照确认值与左右指针均保持原样。单链的预期顺序是从末节点回到根。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0145_binary_tree_postorder_traversal.cpp -o test_p0145
./test_p0145
```

实际执行范围与最终 head 见 PR；未向 LeetCode 提交，不声明 Accepted。
