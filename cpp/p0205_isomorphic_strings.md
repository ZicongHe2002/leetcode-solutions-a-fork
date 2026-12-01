# 205. Isomorphic Strings

原题：<https://leetcode.com/problems/isomorphic-strings/>。两个等长字符串 s、t，长度 1..50000，字符属于 ASCII。判断是否存在一一对应的字符替换将 s 变成 t，顺序保持不变；字符可以映射到自身。接口为 `bool Solution::isIsomorphic(std::string s, std::string t)`。

## 两个方向都记录

forward[a] 保存源字符 a 已经对应的目标字符，backward[b] 保存目标字符 b 对应的源字符，初始均为 -1。逐位置读取 a=s[i]、b=t[i]：若已有 forward[a] 却不等于 b，或已有 backward[b] 却不等于 a，则返回 false；否则同时记录两个方向。

在处理一个前缀后，两个表恰好记录该前缀要求的相互一致的一一对应。下一对字符若违背已有映射，则任意满足所有位置的替换都不可能存在；若不违背，加入这对映射继续保持不变量。完整扫描无冲突时，表内映射就能把每个 s[i] 替换为 t[i]，所以是充分且必要的判定。

只检查源方向不够：s="ab"、t="aa" 会让不同字符 a、b 映到同一字符，必须由反向表拒绝。反过来，s="aa"、t="ab" 违反同一字符只能有一个目标，由正向表拒绝。

使用 -1 而非字符零作为未赋值标记，因此 ASCII NUL 也能参与映射。数组下标先转 unsigned char；官方 ASCII 契约保证范围 0..127。等长由题目保证，所以可同步访问两个字符串。

时间 O(n+128)=O(n)。映射表固定为 256 个 int，扫描辅助空间 O(1)。接口沿用官方的按值字符串参数；若把调用时对输入的形参复制也计入空间，总额外空间为 O(n)，并非零成本传参。

## 验证

独立 oracle 比较所有位置对，要求 `s[i]==s[j]` 与 `t[i]==t[j]` 总是等价；这直接检查等价关系是否相同，不复用映射表实现。8 个固定用例含两个方向的冲突、字符映射到自身、嵌入 NUL 和 ASCII 127。

枚举三字符字母表上长度 1..5 的所有等长字符串对，共 66429 对，另有 1000 对固定种子随机 ASCII 字符串。对长度 50000 的用例，按 x→127-x 构造已知双射，再仅修改最后一个字符使其违反早已建立的对应关系，分别验证 true 与 false；这两个上限用例不运行二次复杂度 oracle。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0205_isomorphic_strings.cpp -o test_p0205
./test_p0205
```

实际运行范围与精确提交见 PR；未向 LeetCode 提交，不声明 Accepted。
