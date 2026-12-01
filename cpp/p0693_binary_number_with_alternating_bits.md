# 693. Binary Number with Alternating Bits

原题：https://leetcode.com/problems/binary-number-with-alternating-bits/

输入正整数1<=n<=2^31-1，检查有效二进制表示的每对相邻位是否不同。
接口为 `bool Solution::hasAlternatingBits(int n)`。

## 从低位到高位逐对检查

先保存最低位n&1，再右移一位。只要剩余n大于0，就取出当前最低位，
与上一位比较；相同立即返回false，否则更新上一位并继续右移。
所有有效位处理完仍无相等相邻位，则返回true。

循环开始时，previous是刚取出的较低一位，n保留尚未检查的更高部分，
此前低位之间的所有相邻对均不相等。下一次取出的位与previous在原表示中恰好相邻，
比较失败就找到真实反例；比较通过并右移后继续维持这一性质。
最后一对是最高位与次高位，因此循环终止时已覆盖所有有效相邻对。
判断从低位向高位进行，不改变“相邻两位不同”的性质。

单个有效位的1没有相邻对，直接返回true。处理完最高位后停止，
不检查表示外的前导零；也不能把整数按固定32位宽度补零后逐位判断。
例如5的有效表示101为true，7的111为false，4的100因两个相邻0为false。
输入及右移后的数始终非负，不涉及负数右移；没有加法、乘法或向符号位左移。
时间O(log n)，最多检查31个有效位，额外空间O(1)。

## 本地验证

10个字面用例覆盖单比特、相邻1、典型交替数、30/31位交替数及最大合法整数。
对1..65535全部值，独立oracle用bitset生成31位字符串，跳过前导零，再比较相邻字符。
另检查31个2的幂（包括有相邻0的情况），以及从1位到31位的所有最高位为1的交替模式。
测试构造左移使用unsigned，并确保传入值仍在合法int范围内。

恒false占位已实际失败；新增独立程序最终运行证据见PR。
未重跑全仓测试，未向LeetCode提交，不声明Accepted。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0693_binary_number_with_alternating_bits.cpp -o test_alternating_bits
./test_alternating_bits
```
