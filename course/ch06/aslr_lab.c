/* ch06 | Linux x86-64 | gcc, see README.md */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <dlfcn.h>

static int g_init = 0x1234;   /* .data */
static int g_bss;             /* .bss  */

static int read_aslr(void)
{
    FILE *f = fopen("/proc/sys/kernel/randomize_va_space", "r");
    int v = -1;

    if (f) {
        if (fscanf(f, "%d", &v) != 1)
            v = -1;
        fclose(f);
    }
    return v;
}

static int parse_bits(int *v)
{
    char line[256];
    char *p, *end;
    int i;

    if (!fgets(line, sizeof line, stdin))
        return 0;
    p = line;
    for (i = 0; i < 7; i++) {
        long x = strtol(p, &end, 0);
        if (end == p)
            return 0;
        v[i] = (int)x;
        p = end;
    }
    return 1;
}

int main(void)
{
    int aslr = read_aslr();
    int local = 0;
    void *heap = malloc(32);
    void *libc_printf = dlsym(RTLD_DEFAULT, "printf");
    int v[7];
    int exp[7];
    int i, ok = 1;

    setvbuf(stdout, NULL, _IONBF, 0);
    if (!heap) {
        puts("malloc 失败");
        return 1;
    }

    printf("=== ASLR 对照：连跑 3 次，比较这 6 个地址 ===\n");
    printf("  1 .text  &main    = %p\n", (void *)(uintptr_t)&main);
    printf("  2 .data  &g_init  = %p\n", (void *)&g_init);
    printf("  3 .bss   &g_bss   = %p\n", (void *)&g_bss);
    printf("  4 heap   malloc() = %p\n", heap);
    printf("  5 stack  &local   = %p\n", (void *)&local);
    printf("  6 libc   dlsym    = %p\n", libc_printf);
    printf("  ASLR  /proc/sys/kernel/randomize_va_space = %d\n", aslr);

    printf("\n请提交 7 个数：ASLR 的值，然后 6 个 0/1（该地址跨运行是否变化，1=变）\n> ");
    if (!parse_bits(v)) {
        printf("输入无效\n");
        return 1;
    }

    /* 期望值：由 ASLR 状态推出，不硬编码 */
    if (aslr != 0 && aslr != 2) {
        puts("当前系统不在本题覆盖的 0、2 档内，仅显示观测值。");
        free(heap);
        return 1;
    }
    if (aslr == 0) {
        for (i = 0; i < 6; i++)
            exp[i] = 0;          /* 关掉 ASLR：什么都不变 */
    } else {
        exp[0] = 0;              /* -no-pie：.text 固定 */
        exp[1] = 0;              /* .data 固定 */
        exp[2] = 0;              /* .bss 固定 */
        exp[3] = 1;              /* 堆随机 */
        exp[4] = 1;              /* 栈随机 */
        exp[5] = 1;              /* libc 随机 */
    }

    if (v[0] != aslr) {
        printf("ASLR 的值不对，去 cat /proc/sys/kernel/randomize_va_space 看看\n");
        return 1;
    }
    for (i = 0; i < 6; i++) {
        if (v[i + 1] != exp[i]) {
            ok = 0;
            printf("第 %d 个地址的判断不对（%s）\n", i + 1,
                   exp[i] ? "它其实会变" : "它其实不变");
        }
    }

    if (ok) {
        printf("flag{4slr_%d_%d%d%d%d%d%d}\n", aslr, exp[0], exp[1], exp[2],
               exp[3], exp[4], exp[5]);
        return 0;
    }
    printf("再跑几次对比一下\n");
    return 1;
}
