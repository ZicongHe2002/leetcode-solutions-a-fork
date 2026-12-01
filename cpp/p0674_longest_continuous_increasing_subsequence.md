# 674. Longest Continuous Increasing Subsequence

原题：https://leetcode.com/problems/longest-continuous-increasing-subsequence/

输入非空，长度1..10000，值在-10^9..10^9。求最长严格递增的连续区间长度，
不可跳过中间元素。接口为 `int Solution::findLengthOfLCIS(vector<int>& nums)`。

## 维护以当前位置结尾的递增后缀

current保存以当前元素结尾的最长严格递增连续后缀长度，best保存已处理前缀中的最优长度。
第一个元素自身构成长度1的区间，因此两者初始化为1。
从下标1开始，如果当前值大于前一个值，将current加1；否则重置为1。
每次用current更新best，最后返回best。

若nums[i]>nums[i-1]，以前一个位置结尾的最长连续递增后缀可以加上当前元素。
任何以i结尾、长度超过1的合法区间去掉末元素后，必然是以i-1结尾的合法区间，
因此新的最长长度恰为此前current+1。
否则相邻边不递增，所有长度超过1且以i结尾的区间都包含这条坏边，
只有当前元素自身合法，故重置为1。按此递推保持后缀不变量；
每个连续区间都有右端点，对所有后缀最优长度取最大就覆盖全局答案。

相等也必须重置，因为要求严格递增。单元素、全相等或完全下降都返回1。
例如 `[1,3,5,4,7]` 的答案是3，不能跳过4得到不连续的 `[1,3,5,7]`。
直接比较数值，不做差值运算；长度计数最多10000，int安全。
时间O(n)，额外空间O(1)，不修改输入。

## 本地验证

8个字面用例覆盖连续性、相等中断、单元素、值域两端、下降、重启及末段最长。
枚举{-10^9,0,10^9}上长度1..8的全部9840个数组。
独立oracle枚举每个连续区间，重新检查其中所有相邻边是否严格递增，
不复用后缀计数递推。另测长度10000的递增、递减、全相等及交替数组。
每次检查输入不变。

零占位已实际失败；新增独立程序最终运行证据见PR。
未重跑全仓测试，未向LeetCode提交，不声明Accepted。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0674_longest_continuous_increasing_subsequence.cpp -o test_lcis
./test_lcis
```
