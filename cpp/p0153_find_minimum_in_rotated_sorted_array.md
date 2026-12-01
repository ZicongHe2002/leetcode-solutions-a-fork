# 153. Find Minimum in Rotated Sorted Array

原题：<https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/>。数组长度 1..5000，值在 -5000..5000 且互不相同。它由严格递增数组循环旋转得到；旋转完整一周也合法，看上去等同未旋转。要求 O(log n) 时间返回最小值。接口为 `int Solution::findMin(vector<int>& nums)`。

## 保持最小值位于闭区间

初始化候选区间 `[left,right]=[0,n-1]`。当区间仍含多个位置时，取偏左中点 mid 并比较 `nums[mid]` 与 `nums[right]`。

- 若中点更大，从 mid 到 right 之间必跨过从较大段到较小段的旋转断点，最小值严格在 mid 右边，所以令 `left=mid+1`。
- 否则中点更小，mid..right 属于同一递增段。该范围内最小值就是 mid，整个区间的最小值只能在 left..mid，所以令 `right=mid`，保留 mid。

互异元素且 mid<right 保证这里没有相等分支。两种更新都保持真正最小值位于闭区间，并使长度至少减半到向上取整；最终 left==right，该位置就是唯一最小值。若数组未发生可见旋转，比较始终缩右端，最后得到首元素。单元素无需循环。

第二种情况不能写成 `right=mid-1`：`[3,1,2]` 的中点正是最小值，排除它就会出错。含重复值的另一题不满足此实现的互异前提，不能无条件沿用本证明。

时间 O(log n)，额外空间 O(1)，输入数组不修改。中点写为 `left+(right-left)/2`，闭区间初始化与循环保证索引有效。

## 验证

独立 oracle 直接线性扫描最小值，不复用二分逻辑。对七个值 `{-5000,-17,-1,0,1,23,5000}` 的每个非空子集，排序后枚举全部旋转，共 448 个数组。总数为所有子集大小之和 `7*2^6`。

另有 8 个手算例，以及长度 5000 的严格递增数组的全部 5000 种旋转，覆盖断点在每个可能位置，包括完整一周。每次调用前后检查原数组未改动。线性 oracle 和旋转生成属于测试成本，不计作生产算法的复杂度。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0153_find_minimum_in_rotated_sorted_array.cpp -o test_p0153
./test_p0153
```

实际执行范围与最终 head 见 PR；未向 LeetCode 提交，不声明 Accepted。
