# 83. Remove Duplicates from Sorted List · C++17

[原题](https://leetcode.com/problems/remove-duplicates-from-sorted-list/)给出有序单链表，结点数 0..300，值在 -100..100，要求每个值只保留一次并返回有序链表。接口为 `Solution::deleteDuplicates(ListNode* head)`。ListNode 由在线评测器或本地测试夹具提供，题解文件不重复定义类型。

用 current 指向当前保留的结点。只要 current 和它的后继都存在，就比较二者：值相同则让 current 的 next 跳过后继，current 留在原位；不同才把 current 移到后继。空表和单结点表都无需修改，直接返回原 head。

有序性保证同值结点连续。循环中，current 之前的保留部分已去重，current 是当前连续同值段保留的第一个原结点。若后继同值，绕过它不会删掉某个值的唯一代表，也不会改变排序；留在原位可继续处理这一段剩余重复。若后继不同，则 current 所在段已完成，移到下一段首结点继续。终止时所有段都只剩一个结点，因此结果正确，且始终保留每段的第一个原结点。

例如 `[1,1,1]` 要连续绕过两个后继；若每次绕过后都前进，会漏掉第三个 1。所有改链只跳向原链表中更后的结点，不会制造回边。循环条件短路检查 current 非空后才访问 next，也确认后继存在后才读取后继的值或 next。实现不改任何结点的 val，也不创建替代结点。

每次比较处理一个尚未归类的后继，或者绕过它，或者推进到它，时间 O(n)，工作空间 O(1)。本实现只断开重复结点与返回链的连接，不擅自释放原始结点；分配所有权留给调用方。仓库测试用 unique_ptr 存储所有输入结点，结束时统一释放，包括已经脱链的结点，因此不会因只遍历结果链释放而遗漏它们。

独立值 oracle 用 `std::set` 获取不同值；另用映射记录每个值首次出现的原结点地址。测试逐项比较返回链的值和这些准确地址，并在预期末尾检查 nullptr，同时检查所有原结点值未改。这样可发现遗漏值、重复、复制新结点、错误代表结点或成环。覆盖五个值各出现 0..4 次的全部 3125 个有序配置（包含空表）、七个手算、四个长度 300 的结构，以及包含全部 201 个合法值的一条链。输出的节点选择比原题仅要求的值结果更具体，是本实现明确保留的性质。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0083_remove_duplicates_from_sorted_list.cpp -o test_list_dedup
./test_list_dedup
```

B（ZicongHe2002）使用 OpenAI Codex 辅助编写。空结果占位实现已在单结点身份断言实际失败；最终执行范围见 PR。未向 LeetCode 提交，不声明 Accepted；真实内容补写后才共同署名。
