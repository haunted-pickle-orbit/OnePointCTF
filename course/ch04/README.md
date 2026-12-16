# ch04 · 两次调用，回来往哪走？

第 04 关 · 正常函数调用　/　笔记改编

下面是三段伪代码。程序从 `main` 开始，`print` 每次只输出一个字符，`call` 等待被调用的函数执行完毕再继续。

```text
main        greet       mark
print A     print C     print E
call greet  call mark   return
print B     print D
return      return
```

按时间顺序写出完整输出。

**提交格式**　连续五个大写字母，不加空格。

## 本地判题

在仓库根目录运行 `python play.py ch04`，输入你的答案。

<details>
<summary>提示</summary>

mark 执行完时，谁在等它？先回到那个函数里看下一行。

</details>

<details>
<summary>核对答案与推导</summary>

**参考提交** `ACEDB`

main 打印 A 后进入 greet，greet 打印 C 后进入 mark。mark 打印 E 并返回，greet 接着打印 D。等 greet 也返回，main 才能打印 B。

</details>

<details>
<summary>学习笔记与感悟</summary>

画调用图时，除了画进入函数的箭头，还要标出每次调用后紧接着的那一行。把返回的箭头也画上，两次返回就分得清了。

*取材于《ch04 学习笔记》§2.5 自画调用图、§3.1 一次调用的完整生命周期。*

</details>

---

[上一关 · ch03](../../course/ch03/README.md)　·　[全部关卡](../../README.md)　·　[下一关 · ch05](../../course/ch05/README.md)
