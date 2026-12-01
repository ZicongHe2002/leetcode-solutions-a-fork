# 492. Construct the Rectangle

原题：https://leetcode.com/problems/construct-the-rectangle/

给定整数面积 `1 <= area <= 10000000`，返回整数长宽 `[L,W]`，
满足 `L*W=area`、`L>=W`，并使差值最小。
接口：`vector<int> Solution::constructRectangle(int area)`。

## 枚举不超过平方根的宽度

从width=1递增枚举，只要 `width <= area/width` 就继续。
如果width整除area，记录为bestWidth。结束后返回 `[area/bestWidth,bestWidth]`。
例如area=20，合法宽度中1、2、4是因数，最终选择4，返回 `[5,4]`。

除法边界对正整数等价于 `width*width<=area`，不需要浮点开方或乘法判断。
area为正，1总是合法因数，所以不会发生除以0或找不到解。

## 最优性和复杂度

任意合法长宽都满足 `W<=sqrt(area)`，其宽度一定会被循环检查；
对每个整除area的宽度，配对长度唯一为area/W。循环记录的始终是已检查的最大合法宽度。

若两个合法宽度 `w1<w2`，则 `area/w1>area/w2` 且 `-w1>-w2`，
相加可得 `area/w1-w1 > area/w2-w2`。因此宽度越大，差值严格越小，
最终记录的最大合法宽度给出全局最优解。

完全平方数在等号处仍被检查，所以可得到差0；质数只能取宽1；面积1返回 `[1,1]`。
循环至多检查floor(sqrt(area))个宽度，时间O(sqrt(area))，额外空间O(1)，返回值大小固定。
输入上界和正值保证所有int操作安全。

## 本地验证

7个字面用例包含样例、最小面积、小质数、合数和平方数。
对area=1..4096逐一比较独立oracle：枚举1..area的所有宽度，筛选面积与长宽顺序，
直接按差值取最小，而不是复用正式实现的平方根边界或最大因数选择。
上限附近另检查9998244的 `[3162,3162]`、10000000的 `[3200,3125]` 和9999991。
三者也由完整宽度枚举核对；测试检查结果乘积和长宽顺序。

空结果占位已实际失败。仅运行新增独立程序，完整运行记录见PR；
未重跑全仓测试，未向LeetCode提交，不声明Accepted。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0492_construct_the_rectangle.cpp -o test_construct_the_rectangle
./test_construct_the_rectangle
```
