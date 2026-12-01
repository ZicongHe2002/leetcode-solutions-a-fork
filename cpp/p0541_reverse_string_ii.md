# 541. Reverse String II

原题：https://leetcode.com/problems/reverse-string-ii/

输入小写字符串长度1..10000，`1<=k<=10000`。
从头每2k个字符构成一段，反转其中前k个；剩余不足k就全部反转，
剩余在k到2k之间则只反转前k个。接口：`string Solution::reverseStr(string s, int k)`。

## 每2k前进，只反转该段的前缀

令start依次为0、2k、4k等。每次反转半开区间
`[start,min(start+k,n))`，其余位置保持原样。最后返回按值传入的字符串。

例如 `abcdefgh`、k=3，第一段abcdef变成cbadef，最后gh不足k，反转为hg，
最终得到 `cbadefhg`。

## 正确性和边界

各段的起点相差2k，反转区间长度不超过k，所以不同段互不重叠。
处理某段前，所有更早的段已符合规则，当前及后续段仍保持原顺序。
若当前段剩余至少k个字符，右端点为start+k，恰好反转前k个；
若不足k，右端点截到n，恰好反转全部剩余字符。
这一操作不改动该段后半部分，也不影响已处理段，故归纳后整串满足要求。

k=1时每次只反转单字符，整串不变；k>=n时一次反转整串；
恰好k或2k的边界由同一个半开区间处理。k为正保证循环前进，
题目上界使start、start+k、2k及最后一次增量均处于int安全范围。
每个字符至多参与一次反转，循环次数为ceil(n/(2k))，总时间O(n)。
函数体除字符串存储外只需O(1)工作空间；官方按值参数和返回结果的存储为O(n)。

## 本地验证

7个字面用例覆盖样例、整段、短末段、k=1、k大于长度和单字符。
对a/b字母表长度1..12的全部8190个字符串，各测k=1..14，共114660组。
另对长度1..100的字母循环串各测k=1..110，共11000组，检查各类段尾边界。
长度10000的字符串再测k=1、2、4999、5000、5001、10000。
独立oracle为每个输出位置计算它应读取的原串下标，不调用reverse，也不原地交换。

原样返回占位已实际在样例上失败。仅运行新增独立程序，精确最终head记录见PR。
未重跑全仓测试，未向LeetCode提交，不声明Accepted。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0541_reverse_string_ii.cpp -o test_reverse_string_ii
./test_reverse_string_ii
```
