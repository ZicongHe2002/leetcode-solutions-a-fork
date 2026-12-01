# 278. First Bad Version

原题：https://leetcode.com/problems/first-bad-version/

## 契约与算法

`1 <= bad <= n <= 2^31-1`；存在首个坏版本，此后所有版本都坏。
平台提供 `bool isBadVersion(int version)`。实现仅查询该接口，不自行定义它；
`Solution::firstBadVersion(int n)` 返回首个坏版本编号。

维护闭区间 `[left, right]`，初值 `[1,n]`。查询
`middle = left + (right-left)/2`：若该版本坏，令 `right=middle`；
若它好，令 `left=middle+1`。区间只剩一个编号时返回它。

## 正确性与数值安全

不变量：首个坏版本始终位于当前闭区间。初始由契约保证。
若中点坏，首个坏版本不晚于中点，保留中点；若中点好，单调性说明
首个坏版本严格晚于中点。两种更新均保留答案。

在 `left<right` 时 `left<=middle<right`，更新后的区间严格变短；
终止时唯一候选就是首个坏版本。`right-left` 非负且不超过 `INT_MAX-1`，
计算中点不会产生 `left+right` 的溢出，`middle+1<=right` 也安全。
所有查询均在 `[1,n]`。`n=1` 时无需查询，由存在性保证答案为 1。

每轮保留的候选数至多为原数的一半向上取整，所以查询次数至多
`ceil(log2(n))`；时间为 `O(log n)`（按一次 API 调用常数时间计），
额外空间为 `O(1)`。

## 本地验证

独立测试用已知阈值提供本地 `isBadVersion`，逐次检查查询范围并计数。
它不是 LeetCode 线上 API 调用。每例同时核对答案及对数查询上界：

- 对 `n=1..256` 的全部 32,896 个合法首坏阈值穷举。
- 6 个大边界，包括 `INT_MAX` 下首坏位置 1、2、中部、倒数第二和最后，
  以及 `n=2^30` 且末版本首次变坏。
- 5,000 个固定种子生成的合法长度与阈值。

先用返回 0 的占位实现确认断言失败，再验证正式实现。
只运行本次新增独立 C++ 测试程序；未重跑全仓测试，未向 LeetCode 提交。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0278_first_bad_version.cpp -o test_first_bad_version
./test_first_bad_version
```
