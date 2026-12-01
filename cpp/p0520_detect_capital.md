# 520. Detect Capital

原题：https://leetcode.com/problems/detect-capital/

输入长度1..100，只含英文大小写字母。合法形式为全大写、全小写或仅首字母大写。
接口：`bool Solution::detectCapitalUse(string word)`。

## 统计大写数量

逐字统计'A'..'Z'的出现次数uppercase。设长度为n，以下任一成立则返回true：

- uppercase=0；
- uppercase=n；
- uppercase=1且首字母大写。

其他情况返回false。例如 `Google` 满足第三项，`gOOgle` 不满足任何项。
`mL` 虽然仅有一个大写字母，但它不在首位，仍不合法。

## 正确性和边界

英文字符只能为大写或小写。uppercase=0当且仅当全小写，
uppercase=n当且仅当全大写。uppercase=1且首位大写当且仅当唯一的大写位于首位，
其余全部小写。因此三个判断分别与题目三种允许形式等价，析取恰好识别全部合法单词。

单字母无论大小写都属于合法形式；非空输入保证front有效。
只有末位大写或首尾两位大写的长单词不会误判为仅首字母大写。
时间O(n)，函数内工作状态O(1)。官方接口按值接收string，调用时的参数副本另占O(n)，
因此若把参数拷贝计入总额外空间则为O(n)。不进行字符串内容修改。

## 本地验证

8个字面用例、全部52个大小写单字母、长度1..16的全部131070种大小写模式。
独立oracle分别检查全大写、全小写和首大写后全小写的逐位置条件，不使用大写计数。
另有5个长度100的输入覆盖三种合法形式以及尾部大写/首尾大写反例。

恒false占位已实际在USA上失败。仅运行新增独立程序，精确最终head记录见PR。
未重跑全仓测试，未向LeetCode提交，不声明Accepted。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0520_detect_capital.cpp -o test_detect_capital
./test_detect_capital
```
