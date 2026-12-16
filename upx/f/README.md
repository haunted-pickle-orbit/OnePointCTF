# upx-f · 输错了，还是没读到？

实验 F · 脱壳结果验证　/　实验记录

下面是原始样例 `main` 的简化逻辑。成功读到一行后，即使内容不匹配，程序也已经完成了读取。EOF 表示在读到任何字符之前，输入就结束了。

```c
if (!ReadLine(input, capacity)) return 2;
if (CheckPassword(input)) return 0;
return 1;
```

要验证修复版在三条路径上与原程序一致，测试员依次提供了**不匹配的一行、直接 EOF、匹配的一行**。这三次应分别记录什么退出码？

**提交格式**　按测试顺序提交三个十进制退出码，用空格分隔。

## 本地判题

在仓库根目录运行 `python play.py upx-f`，输入你的答案。

<details>
<summary>提示</summary>

每次测试都从第一行开始。遇到 return 就结束这次运行。

</details>

<details>
<summary>核对答案与推导</summary>

**参考提交** `1 2 0`

有输入但不匹配时，执行最后的 `return 1`。直接 EOF 时，读取失败，立即返回 2。输入匹配时，第二行返回 0。三项与原实验中修复版的记录一致。

</details>

<details>
<summary>实验复盘</summary>

只看见一次成功提示，很容易就收工了。把输错内容和根本没读到内容分开测，才会发现它们连返回的位置都不同。这三次能说明已测分支一致，文件本身是否逐字节相同还得另外核对。

*取材于《脱壳验证报告》输入与退出码对照、原始样例 original.c 的 main。*

</details>

延伸阅读　[样例 C 源码](../original.c) · [四个版本的实测对照与两次失败记录](../evidence.md)

---

[上一关 · upx-e](../../upx/e/README.md)　·　[全部关卡](../../README.md)　·　[实验手记](../evidence.md)
