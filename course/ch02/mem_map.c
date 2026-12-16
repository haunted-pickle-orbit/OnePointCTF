/* ch02 | Linux x86-64 | gcc, see README.md */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>

/* 链接器提供的边界符号 */
extern char __executable_start[];
extern char _etext[];
extern char __data_start[];
extern char _edata[];
extern char __bss_start[];
extern char _end[];

int g_init = 0x41424344;      /* .data  已初始化全局 */
int g_bss;                    /* .bss   未初始化全局 */
static int g_static = 7;      /* .data  static 全局 */
static const char g_msg[] = "rodata-string";  /* .rodata 只读数据 */

/* 区域代号 */
enum { R_TEXT = 1, R_DATA = 2, R_BSS = 3, R_RODATA = 4, R_HEAP = 5, R_STACK = 6 };

static int classify(const void *p, const void *heap)
{
    uintptr_t a = (uintptr_t)p;

    if (a >= (uintptr_t)__executable_start && a < (uintptr_t)_etext)
        return R_TEXT;
    if (a >= (uintptr_t)_etext && a < (uintptr_t)__data_start)
        return R_RODATA;
    if (a >= (uintptr_t)__data_start && a < (uintptr_t)_edata)
        return R_DATA;
    if (a >= (uintptr_t)__bss_start && a < (uintptr_t)_end)
        return R_BSS;
    /* 本例只有一个待分类的堆指针。 */
    if (p == heap)
        return R_HEAP;
    return R_STACK;
}

int main(void)
{
    int local = 0x55aa;
    void *heap;
    int ans[7];
    int exp[7];
    int i, ok = 1;

    setvbuf(stdout, NULL, _IONBF, 0);
    heap = malloc(64);
    if (!heap)
        return 1;
    memset(heap, 0, 64);

    printf("=== 内存四区图鉴 ===\n");
    printf("先用 gdb 的 info proc mappings（或 cat /proc/<pid>/maps）判断每个对象落在哪个区域，\n");
    printf("再按下面 7 个对象依次提交代号。\n");
    printf("代号：1=.text 2=.data 3=.bss 4=.rodata 5=堆 6=栈\n\n");

    printf("[1] 全局已初始化变量 g_init      地址 = %p\n", (void *)&g_init);
    printf("[2] 全局未初始化变量 g_bss       地址 = %p\n", (void *)&g_bss);
    printf("[3] static 全局变量 g_static     地址 = %p\n", (void *)&g_static);
    printf("[4] 只读字符数组 g_msg           地址 = %p\n", (void *)g_msg);
    printf("[5] malloc 返回的堆块            地址 = %p\n", heap);
    printf("[6] 函数内局部变量 local         地址 = %p\n", (void *)&local);
    printf("[7] 函数 main 的地址             地址 = %p\n", (void *)(uintptr_t)&main);

    printf("\n请依次输入 7 个代号（空格分隔）：");

    for (i = 0; i < 7; i++) {
        if (scanf("%d", &ans[i]) != 1) {
            printf("输入无效\n");
            return 1;
        }
    }

    exp[0] = classify(&g_init, heap);
    exp[1] = classify(&g_bss, heap);
    exp[2] = classify(&g_static, heap);
    exp[3] = classify(g_msg, heap);
    exp[4] = classify(heap, heap);
    exp[5] = classify(&local, heap);
    exp[6] = classify((void *)(uintptr_t)&main, heap);

    for (i = 0; i < 7; i++) {
        if (ans[i] != exp[i]) {
            ok = 0;
            printf("第 %d 项不对\n", i + 1);
        }
    }

    if (ok) {
        printf("flag{mem_m4p_%d%d%d%d%d%d%d}\n",
               exp[0], exp[1], exp[2], exp[3], exp[4], exp[5], exp[6]);
    } else {
        printf("还有不对的项，回到 gdb 里再看看\n");
        return 1;
    }
    return 0;
}
