# 485. Max Consecutive Ones

原题：https://leetcode.com/problems/max-consecutive-ones/

输入是长度1..100000的二进制数组，每个元素只有0或1。返回最长连续1片段的长度。
接口为 `int Solution::findMaxConsecutiveOnes(vector<int>& nums)`，实现不修改输入。

## 后缀长度和全局最大值

扫描数组，current表示当前前缀末尾连续1的个数，best表示已经遇到的最长片段。
读到1就把current加一，读到0则将它重置为0。每次都用current更新best。

例如 `[1,1,0,1,1,1]` 的current依次为1、2、0、1、2、3，最后best为3。
不能累计所有1的数量；中间的0会截断连续片段。

## 正确性、复杂度和边界

空前缀时current与best都为0，不变量成立。设处理新元素前不变量成立：
若新元素为1，新的全1后缀正好是旧后缀追加一位，因此长度加一；
若为0，没有非空全1后缀，因此长度为0。任何新出现的连续1片段都结束于新元素，
它的长度不超过这个新后缀。取旧best与current的最大值，就得到整个新前缀的最优值。
归纳到数组末尾，best就是答案。

每次读入后即更新best，所以末尾的连续1片段无需额外结算。
全0得到0，全1得到数组长度；遇0不会抹掉之前更长的best。
两个计数器都不超过100000，int足够。时间O(n)，额外空间O(1)。

## 本地验证

7个字面用例覆盖两个样例、单元素、最长片段在前/中/后和交替值。
对长度1..15的全部65534个二进制数组，使用独立oracle枚举所有子数组：
二进制子数组的和等于长度，当且仅当它全部为1。取符合条件的最大长度并对比结果。
另测长度100000的全0、全1以及靠近末尾的单个0。每次调用也检查输入没有改变。

零返回占位已实际触发断言失败。新增独立程序的运行记录见PR；未重跑全仓测试，
未向LeetCode提交，不声明Accepted。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0485_max_consecutive_ones.cpp -o test_max_consecutive_ones
./test_max_consecutive_ones
```
