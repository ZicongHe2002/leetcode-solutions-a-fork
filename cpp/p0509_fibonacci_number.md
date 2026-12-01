# 509. Fibonacci Number

原题：https://leetcode.com/problems/fibonacci-number/

输入 `0<=n<=30`。按F(0)=0、F(1)=1及 `F(n)=F(n-1)+F(n-2)` 返回F(n)。
接口：`int Solution::fib(int n)`。

## 两个滚动状态

n为0或1时直接返回n。其余情况令previous=0、current=1，
从index=2到n逐项计算next=previous+current，再把previous移至旧current，
current移至next。只保留计算下一项需要的两个数。

例如n=4，状态依次为 `(0,1)`、`(1,1)`、`(1,2)`、`(2,3)`，返回3。
next必须先保存相加结果，再更新两个状态，避免旧值被覆盖。

## 正确性和边界

进入index轮时，previous=F(index-2)，current=F(index-1)。
初始index=2满足该条件。根据定义，相加得到F(index)，移动状态后，
previous与current分别为F(index-1)与F(index)，从而保持下一轮不变量。
最后一轮index=n后current就是F(n)。0与1由基本情况正确处理。

算法只计算到所需F(n)，没有额外计算F(n+1)。输入上界使所有相加结果至多
F(30)=832040，int安全。时间O(n)，额外空间O(1)；不使用指数递归或浮点近似。
状态都是局部变量，多次调用互不影响。

## 本地验证

测试文件直接列出F(0)..F(30)的31个整数结果，逐个核对全部合法输入，
没有用生产递推循环来生成期望值。再逆序检查31个输入，交替重测6个边界值，
验证重复调用不依赖先前状态。

零返回占位已实际在n=1的断言失败。仅运行新增独立程序，精确最终head记录见PR。
未重跑全仓测试，未向LeetCode提交，不声明Accepted。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0509_fibonacci_number.cpp -o test_fibonacci_number
./test_fibonacci_number
```
