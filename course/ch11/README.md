# ch11 · 库函数的代码放在哪？

第 11 关 · 静态链接　/　笔记改编

同一个程序用了自写函数 draw。两份构建记录都保留了符号信息。

| 构建 | 可执行文件中 draw 的记录 | 运行时依赖 |
| --- | --- | --- |
| A | 未定义，启动时由 libdraw.so 提供 | libdraw.so、libc.so.6 |
| B | 已定义，代码从 libdraw.a 并入 | libc.so.6 |

只看 draw 这个函数，哪份构建把它静态链接进了可执行文件？再答这份构建是否仍依赖共享库。依赖填 1，不依赖填 0。

**提交格式**　构建字母和一个数字，用空格分隔。

## 本地判题

在仓库根目录运行 `python play.py ch11`，输入你的答案。

<details>
<summary>提示</summary>

对 draw 的链接方式和整个程序是否完全静态，是两个范围不同的问题。

</details>

<details>
<summary>核对答案与推导</summary>

**参考提交** `B 1`

B 已经把 draw 的实现并入可执行文件，运行时不再依赖 libdraw.so。但 B 仍依赖 libc.so.6，所以第二项是 1。

</details>

<details>
<summary>学习笔记与感悟</summary>

把第 10 关和第 11 关放在一起看，最有用的对照是库函数的代码最终放在哪里。这里再把范围缩到一个库，就能看出“这个库静态链接”和“整个程序完全静态”之间的区别。

*取材于《ch11 复习》§2.1 静态链接意味着什么、§6 和 ch10 的对比。*

</details>

---

[上一关 · ch10](../../course/ch10/README.md)　·　[全部关卡](../../README.md)　·　[下一关 · ch12](../../course/ch12/README.md)
