# 551. Student Attendance Record I

原题：https://leetcode.com/problems/student-attendance-record-i/

输入长度1..1000，只含A（缺勤）、L（迟到）、P（到勤）。
合格要求同时满足：总缺勤少于2次，且从未连续迟到3天或更多。
接口：`bool Solution::checkRecord(string s)`。

## 区分累计次数与连续后缀

absences累计所有A，lateStreak记录当前前缀末尾连续L的长度。
遇A就增加缺勤总数；遇L就延长迟到后缀，遇A或P都将迟到后缀清零。
任意时刻absences>=2或lateStreak>=3就返回false，扫描结束仍未违规则返回true。

例如 `LLALL` 合格：A会打断迟到连续段，两个LL不能合并成四天连续迟到。
`ALPLA` 不合格：两次A即使不相邻，也已经达到缺勤上限。

## 正确性和提前终止

初始两个计数均为0。每次读入后，absences显然等于已扫描前缀中的A总数；
lateStreak在L时加一、非L时归零，恰好等于该前缀的连续L后缀长度。
当第2个A出现时已违反累计条件；任何连续L段达到3时，扫描第三个L必被检测到。
这些已经出现的违规不会因后续字符消失，因此提前返回false安全。
若扫描完成仍未返回，A最多一个且不存在长度至少3的L段，两个必要条件均满足。

单字符A、L、P都合格；分散的L不算连续，A和P都必须重置迟到后缀。
时间O(n)，函数内计数状态O(1)；官方string按值参数副本另占O(n)。
计数在很小的阈值处就终止，不存在整数范围问题。

## 本地验证

10个字面记录覆盖样例、单字符、非相邻缺勤、A/P打断迟到和交替迟到。
枚举长度1..10的全部88572个A/L/P记录，与独立字符串搜索oracle对照：
首个A与末个A位置相同代表最多一次A（都未出现时也相同），且不能找到子串LLL。
另有6个长度1000输入，包括远距离两次缺勤和末尾首次出现LLL。

恒false占位已实际在PPALLP上失败。仅运行新增独立程序，精确最终head记录见PR。
未重跑全仓测试，未向LeetCode提交，不声明Accepted。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0551_student_attendance_record_i.cpp -o test_student_attendance_record_i
./test_student_attendance_record_i
```
