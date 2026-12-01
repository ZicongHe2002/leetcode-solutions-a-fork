# 203. Remove Linked List Elements

原题：<https://leetcode.com/problems/remove-linked-list-elements/>。给定无环单链表与目标 val，移除值等于 val 的所有节点并返回新头节点。节点数 0..10000，节点值 1..50，val 为 0..50。接口为 `ListNode* Solution::removeElements(ListNode* head, int val)`；ListNode 由 LeetCode 或调用方提供。

## 用前驱统一删除位置

创建一个局部哨兵 dummy，使其 next 指向原头节点；previous 初始指向 dummy。每次只检查 previous 的后继：若其值等于目标，就将 previous->next 改接到后继的后继；否则令 previous 向前走一步。最后返回 dummy.next。

循环开始时，dummy 后到 previous 的部分恰好是已处理节点中应该保留的节点，顺序未变；previous->next 是第一个尚未处理的节点。删除分支跳过当前节点，previous 保持原位，保证连续匹配的节点会逐个检查。保留分支将当前节点纳入已经正确处理的前缀，再前进 previous，因此不变量保持。

每轮都处理一个原节点，未处理后缀严格缩短。后继为空时处理完成，dummy.next 指向所有且仅有不匹配节点，并保持原顺序及原节点身份。删头无需特殊分支；空链表、全部删除、连续删头或删尾也遵循同一逻辑。

例如 [2,2,1,2,2] 删除 2 得到原来的节点 1。若在删除之后也推进 previous，会跳过紧邻的另一个 2，因此删除分支不能推进前驱。

时间 O(n)，额外空间 O(1)。函数只修改链接，不分配新链表节点、不修改节点值。传入节点的存储由调用方拥有，本函数不 delete 节点；调用方仍负责按其所有权规则释放原始存储。局部 dummy 不属于返回链表，返回的是它的 next，不是 dummy 的地址。

## 验证

测试用预留容量的 vector 持有所有原节点，避免地址因扩容改变。独立预期直接过滤原始数组，保存应该保留的节点地址。逐项比较返回链的地址、顺序和最终空指针，并检查所有原节点的值未变；这能发现复制值、错误保留重复节点或产生环的问题。

6 个固定用例覆盖示例、空链、全部删除、连续匹配、目标 0 和单个上界值。枚举长度 0..7、值域 {1,2,3} 的全部 3280 个列表，分别删除 0、1、2、3、50，共 16400 次检查。另有 10000 节点的全部删除、全部保留与混合列表三个上限用例。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0203_remove_linked_list_elements.cpp -o test_p0203
./test_p0203
```

实际运行范围和最终提交见 PR；未向 LeetCode 提交，不声明 Accepted。
