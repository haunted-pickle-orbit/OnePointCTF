# ch01 · 栈帧里有两个地址

第 01 关 · 栈帧解剖　/　原题整理

在 x86-64 Linux 上，`main` 调用了 `frame_probe`。下面是函数序言执行完后的记录。`rbp` 是这一帧的基址，内存表每格宽 8 字节。第一格保存调用者的 `rbp`，下一格保存返回地址。

```text
rbp = 0x7fffffffdc20
rsp = 0x7fffffffdbe0

从左列的地址开始读       第 1 格             第 2 格
0x7fffffffdc20         0x7fffffffdc60      0x40137c
```

函数正常返回后会从哪条指令继续？调用者与当前函数的帧基址相差多少字节？

**提交格式**　依次提交返回地址和帧基址之差，用空格分隔。

## 本地判题

在仓库根目录运行 `python play.py ch01`，输入你的答案。

<details>
<summary>提示</summary>

先遮住 rsp。表格左侧给的是读内存的起点，右侧两格才是读出的内容。

</details>

<details>
<summary>自己编译这道题</summary>

在 Linux x86-64 或 WSL 中进入本关目录，使用 [这份源码](ch01_frame.c) 编译。

```bash
gcc -O0 -g -fno-omit-frame-pointer -no-pie -Wno-frame-address ch01_frame.c -o lab
```

运行 `./lab` 查看提示。用 `gdb -q ./lab` 打开程序，在 `frame_probe` 完成函数序言后，分别观察 `p/x $rbp` 和 `x/2gx $rbp`。退出 GDB 后，运行 `./lab 返回地址 帧基址之差`，将两个中文占位词换成本次观察值。

C 程序核对本次构建和运行的结果。若与上面的记录不同，以你自己的程序为准。

</details>

<details>
<summary>核对答案与推导</summary>

**参考提交** `0x40137c 0x40`

第二格的内容是 `0x40137c`。第一格保存着调用者的帧基址，减去当前的帧基址，得到 `0x7fffffffdc60 − 0x7fffffffdc20 = 0x40`，也就是 64 字节。

</details>

<details>
<summary>做题时的疑问和感悟</summary>

> 寄存器不是只有编号和内容吗？为什么有两个地址？`x` 和 `p` 有什么区别？

`p/x $rbp` 打印寄存器里的数。`x/2gx $rbp` 把这个数当成起点，再去读两格内存。把“从哪儿读”和“读到了什么”分成两列，画栈帧就容易了。

笔记里还有一次，切到上一帧才想起来做减法，结果算出了 0。换帧前要先记下原来的 `rbp`。这一次 `rbp − rsp` 碰巧也等于 64，两个式子用的却是不同的端点。

*取材于《ch01 学习笔记》问题 3、实战记录 10.1、踩坑表第 3 条。*

</details>

---

[全部关卡](../../README.md)　·　[下一关 · ch02](../../course/ch02/README.md)
