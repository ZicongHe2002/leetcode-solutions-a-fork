# 374. Guess Number Higher or Lower

原题：https://leetcode.com/problems/guess-number-higher-or-lower/

隐藏数字 pick 固定且在1..n内，`1 <= n <= 2^31-1`。
平台提供 `int guess(int num)`：查询值比 pick 大返回-1，比 pick 小返回1，相等返回0。
接口为 `int Solution::guessNumber(int n)`，实现中仅声明平台回调，平台负责提供定义。

## 用查询排除不可能的一半

维护包含 pick 的闭区间 `[low,high]`，从 `[1,n]` 开始。
每次查询中点：返回0直接找到答案；返回-1说明中点太大，将 high 设为中点减1；
返回1说明中点太小，将 low 设为中点加1。只剩一个数时，由契约可直接返回它。
正负号表示的是查询值和目标的关系，方向不能交换。

## 正确性与数值安全

不变量是 pick 始终在当前闭区间内。初始由题目保证。
查询太大时，所有大于等于中点的数都不可能是目标；查询太小时，
所有小于等于中点的数都不可能是目标。因此两次区间更新保持不变量，且不会移除答案。
每次非相等更新都排除中点和至少一半候选，所以严格缩小区间。
终止时区间内只有一个数，由不变量它必为 pick，无须再调用一次 API。

使用 `low+(high-low)/2`，避免 `low+high` 在 n 接近 INT_MAX 时溢出。
循环内 low<high，偏左中点最多为 high-1，故中点加1安全。
只有目标比中点小时才执行中点减1；目标至少为1，保证这种分支的中点至少为2。
所有查询及边界都在合法 int 范围内。

时间及 API 调用次数为 O(log n)，额外空间 O(1)。n=1时无需查询即可返回1。

## 本地验证

测试提供固定隐藏值的受控平台回调，实际执行正式 Solution。
每次调用检查查询范围，并限制调用次数不超过 n 的二进制位数；最终结果须等于隐藏值。
覆盖5个字面场景、n=1..200下全部20100个合法隐藏值组合、
30个2的幂上界的端点与中点，以及INT_MAX范围的5个极端隐藏值，共95个边界游戏。

零返回占位已实际失败。仅运行新增独立目标，未重跑全仓测试，未向 LeetCode 提交；
正式运行证据记在 PR 中，受控回调测试不冒充平台运行记录。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0374_guess_number_higher_or_lower.cpp -o test_guess_number
./test_guess_number
```
