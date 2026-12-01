# 303. Range Sum Query - Immutable

原题：https://leetcode.com/problems/range-sum-query-immutable/

## 契约与接口

数组长度 n 为 1..10,000，元素范围为 [-100,000,100,000]。
构造 `NumArray(vector<int>& nums)` 后，调用 `sumRange(left,right)` 查询两端都包含的和，
保证 `0<=left<=right<n`，同一对象最多查询 10,000 次。这里使用题目指定的
`NumArray` 类，不添加 `Solution` 包装；对象不提供修改元素的操作。

## 前缀和与正确性

创建长度 n+1 的 `prefix`，其中 `prefix[0]=0`，并依次令
`prefix[i+1]=prefix[i]+nums[i]`。归纳可得 `prefix[k]` 恰是下标 `[0,k)` 的和。
区间 `[left,right]` 因而等于 `prefix[right+1]-prefix[left]`：
减去的部分恰好是目标区间之前的前缀，没有丢掉 right 处的元素。

首个查询可从 0 开始，无需特殊分支；单元素和末元素查询也用同一公式。
构造函数仅保存自己的前缀数组，不修改传入数组，查询也不改变对象状态。
负数不会破坏相减恒等式，多个查询可任意重复。

任一前缀或区间的绝对和至多 `10000*100000=10^9`，符合本题 32 位 `int` 范围。
构建中每一步是某个合法前缀之和，查询差值是合法区间之和，均不会溢出。
构造耗时 `O(n)`，每次查询 `O(1)`，额外存储 `O(n)`；
不能把预处理成本省略为整个对象始终 O(1)。

## 本地验证

3 个字面查询核对示例结果。对长度 1..6、元素取 -2..2 的全部 19,530 个数组，
查询每个合法区间，并以直接逐元素求和为独立 oracle，同时检查输入不变。
上限验证包括 10,000 个最大正数、10,000 个最小负数和正负交替数组；
后者对同一对象实际进行 10,000 次查询，分别与直接求和比较。

返回零的占位已实际使测试失败，正式实现通过新增独立 C++ 程序。
未重跑全仓测试，未向 LeetCode 提交。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0303_range_sum_query_immutable.cpp -o test_range_sum
./test_range_sum
```
