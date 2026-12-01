# 367. Valid Perfect Square

原题：https://leetcode.com/problems/valid-perfect-square/

输入 `1<=num<=2^31-1`，接口 `bool Solution::isPerfectSquare(int num)`。
要求不使用 `sqrt` 等内置求根函数。本实现完全使用整数运算。

## 二分候选根

若正整数 num 有整数平方根，它必在 `[1,num]` 中。
对该闭区间二分，计算中点的平方：等于 num 时返回真，小于 num 时向右寻找，
大于 num 时向左寻找。区间变空仍未找到则返回假。

## 正确性、终止与数值范围

正整数的平方严格递增，因此中点平方小于 num 时，不大于中点的数都不可能是根；
反之，中点平方大于 num 时，不小于中点的数都不可能是根。
这两种更新都只排除不可能的候选，维持“若根存在，则位于当前区间”的不变量。
未直接返回的每一步都排除中点并缩短区间，故最终要么找到准确平方根，要么证明不存在。

边界、中点和乘积都使用 `long long`。整个搜索中的中点不超过 `2^31-1`，
所以平方小于 `2^62`，能放入至少 64 位的有符号 long long。
不能先用 int 计算乘积再赋给 long long，因为那样溢出已经发生。
差值中点 `left+(right-left)/2` 以及加减一也在该类型范围内。
不使用浮点相等比较或近似取整。

时间 `O(log num)`，额外空间 `O(1)`。输入 1 在第一次比较即返回真。

## 本地验证

8 个字面结果覆盖最小值、相邻非平方数、最大合法平方数 2,147,395,600、其后一值和 INT_MAX。
测试预先按根递增生成完整的 46,340 个正 int 平方数，以这个独立集合的成员关系为 oracle。
核对 1..100,000 的每个数、全部平方数及合法邻值、5,000 个固定种子合法 int 输入。
oracle 不复用生产二分根的区间更新，也不用浮点求根。

恒假占位已实际失败，正式实现通过新增独立 C++ 测试。
未重跑全仓测试，未向 LeetCode 提交。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0367_valid_perfect_square.cpp -o test_perfect_square
./test_perfect_square
```
