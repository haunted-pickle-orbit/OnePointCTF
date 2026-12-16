# ch08 · 同一个 main，两份答案

第 08 关 · PIE 观察　/　原题整理

同一份源码生成了两个可执行文件。PIE 是位置无关可执行文件。本题的 `EXEC` 类型值是 2，`DYN` 类型值是 3。每页 `0x1000` 字节。

| 构建 | ELF 类型 | 本次运行的 main 入口 |
| --- | --- | --- |
| 非 PIE | `EXEC` | `0x40129d` |
| PIE | `DYN` | `0x5555555552ba` |

分别求两行的类型值和 `main` 在当前页内的字节偏移。

**提交格式**　按表格顺序，每行交类型值和页内偏移，共 4 个数，用空格分隔。

## 本地判题

在仓库根目录运行 `python play.py ch08`，输入你的答案。

<details>
<summary>提示</summary>

一位十六进制数占 4 位。页内偏移占 12 位，要看末尾几位十六进制数？

</details>

<details>
<summary>自己编译这道题</summary>

在 Linux x86-64 或 WSL 中进入本关目录，使用 [这份源码](pie_lab.c) 编译。

```bash
gcc -O0 -g -fno-omit-frame-pointer -fno-pie -no-pie pie_lab.c -o lab-nopie
gcc -O0 -g -fno-omit-frame-pointer -fPIE -pie pie_lab.c -o lab-pie
```

用 `readelf -h` 分别查看这两个文件的类型，再用 `nm` 查看各自的 `main`。运行 `./lab-nopie`、`./lab-pie`，各提交当前程序对应的 2 项。题面判题器合并两份历史记录，共收 4 项。

C 程序核对本次构建和运行的结果。若与上面的记录不同，以你自己的程序为准。

</details>

<details>
<summary>核对答案与推导</summary>

**参考提交** `2 0x29d 3 0x2ba`

除以 `0x1000` 取余即可。两份文件的入口地址末三位分别为 `29d` 和 `2ba`。这里比较的是两个已知构建，单独见到 `DYN` 也可能是共享库。

</details>

<details>
<summary>做题时的疑问和感悟</summary>

> 低 12 位怎么取（我抄成了 pie 的值）

这次真把 PIE 那一行的结果抄给了非 PIE。反复启动同一份文件，与用同一份源码编出两个文件，是两个实验。页对齐的加载基址改变时，同一份文件里的页内偏移可以不变。重新编译后，函数的位置就可能变了。

还要看清断点停在哪里。已经走到 `main + 0xf` 时，当前指令和函数入口之间已经差了 15 字节。

*取材于《ch08 学习笔记》问题 12、易混与坑第 1、3 条及核对表。*

</details>

---

[上一关 · ch07](../../course/ch07/README.md)　·　[全部关卡](../../README.md)　·　[下一关 · ch09](../../course/ch09/README.md)
