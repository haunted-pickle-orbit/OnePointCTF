# ch10 · 谁负责把库装进来？

第 10 关 · ELF 动态依赖　/　笔记改编

同一份工程留下了三条记录。

```text
A   ELF NEEDED     libc.so.6
B   构建日志       ld ... -o hello
C   ELF INTERP     /lib64/ld-linux-x86-64.so.2
```

INTERP 指定启动时由系统交给哪个程序处理动态装载，NEEDED 列出所依赖的共享库。请按“构建时链接器、启动时动态加载器、需要的 C 共享库”这一顺序，分别写出三者的文件名，省略路径。

**提交格式**　三个文件名，用空格分隔，保留点号、数字和连字符。

## 本地判题

在仓库根目录运行 `python play.py ch10`，输入你的答案。

<details>
<summary>提示</summary>

路径中最后一个斜杠后面的部分才是文件名。特别留意 ld 和 ld-linux 的区别。

</details>

<details>
<summary>核对答案与推导</summary>

**参考提交** `ld ld-linux-x86-64.so.2 libc.so.6`

构建日志里的 ld 把目标文件链接成 hello。启动时，系统按 INTERP 指定的路径启动动态加载器 ld-linux-x86-64.so.2，它会处理 NEEDED 中列出的 libc.so.6 等依赖。

</details>

<details>
<summary>学习笔记与感悟</summary>

笔记里容易混的是几个长得很像的名字。按时间分开就清楚了。ld 出现在构建阶段，ld.so 负责运行时装载。再分清库的统称 libc、GNU 的实现 glibc 和本例的共享库文件 libc.so.6。

*取材于《ch10 复习》§2.2 libc、glibc 与 ld.so，§6 概念上的六个纠正。*

</details>

---

[上一关 · ch09](../../course/ch09/README.md)　·　[全部关卡](../../README.md)　·　[下一关 · ch11](../../course/ch11/README.md)
