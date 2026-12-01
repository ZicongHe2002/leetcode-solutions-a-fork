# 557. Reverse Words in a String III

原题：https://leetcode.com/problems/reverse-words-in-a-string-iii/

输入长度1..50000的可打印ASCII字符串，至少一个单词，无首尾空格，单词间恰一个空格。
只反转每个单词的字符顺序，保留空格及单词顺序。
接口：`string Solution::reverseWords(string s)`。

## 在空格和串尾结算一个单词

start记录当前单词起点，end从0扫描到n。遇到空格或end==n时，
反转半开区间 `[start,end)`，再把start移到end+1。
最后返回按值传入的字符串，所有交换都在单词区间内完成。

例如 `ab cd ef` 的三个单词各自反转，得到 `ba dc fe`。
标点也是单词内字符，因此 `a! 9?` 得到 `!a ?9`。

## 正确性和边界

遇到分隔符时，start到end之间恰好包含当前完整单词，反转区间不包含空格。
所有已处理单词已正确反转，当前词之后的内容尚未改变。反转当前词保持这一不变量，
再移到下一词起点继续，最终每个单词恰好处理一次。
末尾没有空格，所以额外扫描end==n的哨兵位置，保证最后一个单词也被处理。
判断先检查end==n，利用短路求值避免在哨兵处读取s[end]。

不同单词区间不相交，空格从不参与交换，因此空格位置和单词先后保持。
单字符词反转不变，只有一个词时直接处理整个区间。
end==n后设置的start=n+1不再被使用。长度上界保证int索引及增量安全。
扫描和反转总共O(n)时间，除字符串存储外O(1)工作空间；按值参数和返回值存储O(n)。

## 本地验证

6个字面输入覆盖样例、单字符、多个词、标点与单词尾部。
在a/b/空格字母表上枚举长度1..9的全部字符串，筛选符合单空格且无首尾空格的7722个输入。
独立oracle使用输入流分词，用反向迭代器构造每个反转词，再以单空格连接，
不复用生产实现的哨兵扫描或原位区间反转。
另测长度50000的可打印ASCII单词，以及24999个空格分隔的长度49999和50000输入。

原样返回占位已实际失败。仅运行新增独立程序，精确最终head记录见PR。
未重跑全仓测试，未向LeetCode提交，不声明Accepted。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0557_reverse_words_in_a_string_iii.cpp -o test_reverse_words_in_a_string_iii
./test_reverse_words_in_a_string_iii
```
