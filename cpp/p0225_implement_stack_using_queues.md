# 225. Implement Stack using Queues

原题：<https://leetcode.com/problems/implement-stack-using-queues/>。实现 MyStack 的 push、pop、top、empty，保持后进先出；仅可使用队列尾部入队、头部读取/出队、大小和空检查。x 为 1..9，每个对象最多 100 次操作，pop 和 top 保证在非空时调用。本解同时满足只用一个队列的后续要求。

## 将新入栈元素旋转到队头

队列从头到尾始终按栈顶到栈底排列。push(x) 先记住原大小 m，将 x 入队到尾部，然后恰好执行 m 次“取队头、入队到尾、移除原队头”。原来的所有元素被依次移到 x 后方，相对顺序不变，x 成为新的队头。

若原队列为 [a,b,c]（a 是栈顶），入队 x 得到 [a,b,c,x]；旋转三次变成 [x,a,b,c]，正好是新栈。空栈时 m=0，无须旋转。必须只旋转原大小，若连新元素也旋转一次，就会回到原来的入队顺序。

初始空队列满足不变量。push 通过上述旋转保持它；pop 读取并移除队头，正好删除栈顶；top 读取队头而不修改队列；empty 返回队列是否为空。因此四种操作都符合栈语义。

实现只使用 std::queue 的 push、front、pop、size、empty，没有索引、尾部读取/删除、迭代器或第二个存储容器。合法调用前提保证 front/pop 时非空，不额外规定非法空栈操作的返回值。

若操作前栈中有 m 个元素，push 时间 O(m+1)，pop、top、empty 时间 O(1)。队列总存储 O(m)，操作使用的临时空间 O(1)。

## 验证

独立模型使用 vector 的尾部操作表示真实栈。固定序列核对官方示例、出栈顺序、清空。再枚举长度至多 6 的有效操作前缀：push(1)、push(9)、合法 pop、合法 top、empty。每个状态核对空性与栈顶；复制对象只用于测试分支隔离，不是生产算法的一部分。

另运行 200 条固定种子的随机序列，每条 50 次动作并在每次后检查 empty，共 100 次方法调用，严格遵守调用数和合法 pop/top 前提。上限序列先 push 50 次再 pop 50 次，验证重复值与完整逆序。

```console
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/cpp/test_p0225_implement_stack_using_queues.cpp -o test_p0225
./test_p0225
```

实际运行范围与最终提交见 PR；未向 LeetCode 提交，不声明 Accepted。
