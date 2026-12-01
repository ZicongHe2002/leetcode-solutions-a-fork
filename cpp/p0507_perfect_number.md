# 507. Perfect Number

原题：https://leetcode.com/problems/perfect-number/

输入整数 `1<=num<=100000000`。若num等于它全部正真因数之和则为完全数；
真因数不包含num自身。接口：`bool Solution::checkPerfectNumber(int num)`。

## 配对枚举真因数

num=1没有正真因数，直接返回false。否则把因数1先计入sum。
从divisor=2枚举到 `divisor<=num/divisor`。若整除num，就加入divisor及其配对因数
partner=num/divisor；当二者相等时只加入一次。最后比较sum与num。

例如28先计1，再由2得到14，由4得到7，和为28。
不列举固定的完全数表，因此结论来自当前输入的真因数定义。

## 正确性和数值边界

每个大于1的真因数d都与num/d成对。因数对中至少一个不超过平方根，
较小者必在循环中被检查；相应因数对因此全部被找到。
不同较小因数对应不同因数对，且平方根自配对只加一次，所以没有遗漏或重复。
从2起枚举且先单独加入1，既不丢失1，也不会把num本身加入。
所得sum恰为全部正真因数之和，因此比较结果等价于完全数定义。

对正整数，除法循环条件等价于divisor²<=num，避免浮点边界和乘法判定。
sum使用long long。所有真因数都在1..num-1，即使用这整个区间求和作为宽松上界，
也小于5×10^15，处于64位有符号范围内。
质数只有真因数1，完全平方数中平方根计一次；合数的约数和大于num时也应返回false。
时间O(sqrt(num))，额外空间O(1)。

## 本地验证

11个字面输入包括6、28、496、8128、33550336这些正例，以及最小值、质数、
过量约数和、平方数与最大输入等反例。
对1..100000的每个输入，独立筛法把每个divisor加到其至少两倍的所有倍数，
先构造完整真因数和表，再比较判定；不使用平方根配对。
33550336、99999989、100000000还使用1..num/2逐项整除检查的独立oracle核验。

恒false占位已实际在28上失败。仅运行新增独立程序，精确最终head的运行记录见PR。
未重跑全仓测试，未向LeetCode提交，不声明Accepted。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0507_perfect_number.cpp -o test_perfect_number
./test_perfect_number
```
