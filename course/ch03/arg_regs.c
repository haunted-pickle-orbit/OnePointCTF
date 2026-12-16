/* ch03 | Linux x86-64 | gcc, see README.md */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

static long g_a7, g_a8, g_off;
static long g_ret;

/*
 * 8 个参数：前 6 个走寄存器，第 7、8 个只能走栈。
 * 用 noinline 阻止内联，用 -O0 让参数老老实实待在栈上。
 */
__attribute__((noinline))
static long f8(long a1, long a2, long a3, long a4,
               long a5, long a6, long a7, long a8)
{
    volatile unsigned long sum;
    sum = (unsigned long)a1 + (unsigned long)a2 + (unsigned long)a3 +
          (unsigned long)a4 + (unsigned long)a5 + (unsigned long)a6 +
          (unsigned long)a7 + (unsigned long)a8;

    g_a7 = a7;
    g_a8 = a8;
    /* a7 这个"参数"在栈上的位置，减去本函数的 rbp */
    g_off = (long)((uintptr_t)&a7 - (uintptr_t)__builtin_frame_address(0));
    return (long)sum;
}

static int parse3(unsigned long *v)
{
    char line[256];
    char *p, *end;
    int i;

    if (!fgets(line, sizeof line, stdin))
        return 0;
    p = line;
    for (i = 0; i < 3; i++) {
        v[i] = strtoull(p, &end, 0);
        if (end == p)
            return 0;
        p = end;
    }
    return 1;
}

int main(void)
{
    unsigned long v[3];

    setvbuf(stdout, NULL, _IONBF, 0);

    g_ret = f8(0x1111, 0x2222, 0x3333, 0x4444, 0x5555, 0x6666,
               0x1122334455667788UL, 0x99aabbccddeeff00UL);

    printf("=== 参数都去哪了 ===\n");
    printf("f8 已经调用完毕，返回值（在 rax 里）= 0x%lx\n", (unsigned long)g_ret);
    printf("现在请提交三个数：a7 的值、a8 的值、a7 相对 rbp 的偏移。\n");
    printf("支持十进制和 0x 十六进制，空格分隔。\n> ");

    if (!parse3(v)) {
        printf("输入无效\n");
        return 1;
    }

    if (v[0] == (unsigned long)g_a7 &&
        v[1] == (unsigned long)g_a8 &&
        v[2] == (unsigned long)g_off) {
        printf("flag{4rg5_%lx_%lx_%lx}\n",
               (unsigned long)g_a7, (unsigned long)g_a8,
               (unsigned long)g_off);
    } else {
        printf("不对。提示：返回值已经告诉你了，再去 f8 里看看寄存器和栈。\n");
        return 1;
    }
    return 0;
}
