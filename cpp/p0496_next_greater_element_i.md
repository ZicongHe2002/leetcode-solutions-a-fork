# 496. Next Greater Element I

原题：https://leetcode.com/problems/next-greater-element-i/

两个数组各自元素唯一，nums1是nums2的子集，长度满足 `1<=n<=m<=1000`，
值在0..10000。对nums1中的每个值，返回它在nums2右侧**第一个**更大值，不存在则返回-1。
输出保持nums1的查询顺序。接口为
`vector<int> Solution::nextGreaterElement(vector<int>& nums1, vector<int>& nums2)`。

## 用递减栈保存尚未找到答案的值

从左到右读nums2，pending栈保存尚未遇到右侧更大值的元素，栈底到栈顶严格递减。
新值value大于栈顶时，给栈顶元素记录答案value并弹出，重复直到栈空或栈顶更大。
然后将value的默认答案记为-1并入栈。最后按nums1顺序查询答案表。
数组内值唯一，因此可以按值而非位置建表。输入数组均不修改。

例如nums2为 `[2,5,3,1,4]`，2的答案是5，1的答案是4。
2的答案不是右侧所有更大值中的最小值3，而是位置最早的5。

## 正确性

扫描前栈为空。扫描value时，被弹出的每个x都位于value左边且x<value。
如果x与value之间早有更大元素，扫描那个元素时，栈中x上方的值都小于x，
会先被弹出，继而x也会被弹出；这与x仍留在栈中矛盾。
因此当前value恰为x右侧第一个更大值。

弹出结束后，栈顶若存在就大于value；追加value保持严格递减。
已经得到答案的元素不再入栈，不会被较晚值覆盖。扫描结束仍在栈中的元素
右侧没有更大值，保留-1正确。nums1的全部值都在表中，因此按查询顺序取值即可。

每个nums2元素入栈一次、至多出栈一次。使用unordered_map时，哈希操作期望常量时间，
所以期望总时间O(m+n)；病态哈希冲突下最坏为O(m²+mn)，不声称确定性线性时间。
栈和表额外空间O(m)，结果空间O(n)。递增序列会连续结算，递减序列全部保留-1；
值0、10000和单元素也由同一逻辑处理。

## 本地验证

6个字面用例覆盖两个样例、最近位置与最小值的差别、反向查询、单元素及值域边界。
对长度1..7的全部5913个排列，分别查询反向的全部元素与隔位子集，共11826组。
独立oracle对每个查询先定位，再向右逐项寻找第一个更大值，不使用单调栈。
另检查长度1000的递增、递减和交错高低排列。每次均确认两个输入数组不变。

空结果占位已实际失败。仅运行新增独立程序，最终head的实际编译运行记录见PR。
未重跑全仓测试，未向LeetCode提交，不声明Accepted。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0496_next_greater_element_i.cpp -o test_next_greater_element_i
./test_next_greater_element_i
```
