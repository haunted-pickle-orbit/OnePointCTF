# ch07 · 能启动的文件，栈也能执行吗？

第 07 关 · NX 对照　/　原题整理

两份程序的磁盘文件权限都是 `-rwxr-xr-x`。表里是对应的 ELF 栈标记和运行时栈映射。字母 `R/r`、`W/w`、`E/x` 分别代表读、写和执行。末尾的 `p` 代表私有映射。

| 样例 | ELF 的 GNU_STACK 标记 | 运行时 [stack] |
| --- | --- | --- |
| A | `RW` | `rw-p` |
| B | `RWE` | `rwxp` |

对每一行，分别写出栈是否可执行（可执行为 1，否则为 0）、运行时权限掩码、文件中 GNU_STACK 的 `p_flags`。后两项都按读 4、写 2、执行 1 求和。

**提交格式**　每个样例交 3 个数，A 在前，B 在后。用空格分隔全部 6 项。

## 本地判题

在仓库根目录运行 `python play.py ch07`，输入你的答案。

<details>
<summary>提示</summary>

磁盘文件的执行权限和进程中的栈映射是两个不同的问题。只在表格的两列里找依据。

</details>

<details>
<summary>自己编译这道题</summary>

在 Linux x86-64 或 WSL 中进入本关目录，使用 [这份源码](nx_lab.c) 编译。

```bash
gcc -O0 -g -fno-omit-frame-pointer -Wl,-z,noexecstack nx_lab.c -o lab
```

此处只构建 A 的权限检查器。用 `readelf -lW ./lab` 核对 `GNU_STACK`，运行 `./lab` 查看栈映射。检查器每次接收本程序的 3 项，题面判题器则将 A、B 两份历史记录合并为 6 项。

C 程序核对本次构建和运行的结果。若与上面的记录不同，以你自己的程序为准。

</details>

<details>
<summary>核对答案与推导</summary>

**参考提交** `0 6 0x6 1 7 0x7`

A 的运行时栈有读写权限，掩码为 `4 + 2 = 6`，文件也标为 `RW`。B 多一项执行权限，所以对应两个掩码都是 7。

</details>

<details>
<summary>做题时的疑问和感悟</summary>

原笔记记了两次误判。一次看到文件权限里的 `x`，就顺手判定栈也可执行。另一次把 `rw-p` 末尾的 `p` 也加进了掩码。复盘时可以把表分成“文件能否启动”“文件要求怎样的栈”“这次运行实际拿到了什么权限”三列，分别写清楚每一列在描述谁。

*取材于《ch07 学习笔记》易混与坑第 2、3 条及核对表。*

</details>

---

[上一关 · ch06](../../course/ch06/README.md)　·　[全部关卡](../../README.md)　·　[下一关 · ch08](../../course/ch08/README.md)
