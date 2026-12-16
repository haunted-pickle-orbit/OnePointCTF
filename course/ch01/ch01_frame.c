/* ch01 | Linux x86-64 | gcc, see README.md */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>

static uintptr_t g_saved_ret = 0;   /* frame_probe 里记录的返回地址 */
static uintptr_t g_frame_gap = 0;   /* main 的 rbp 与 frame_probe 的 rbp 之差 */

__attribute__((noinline))
static long frame_probe(long a, long b, long c)
{
    volatile long local_a = a + 0x11;
    volatile long local_b = b + 0x22;
    volatile long local_c = c + 0x33;

    g_saved_ret  = (uintptr_t)__builtin_return_address(0);
    g_frame_gap  = (uintptr_t)__builtin_frame_address(1)
                 - (uintptr_t)__builtin_frame_address(0);

    printf("[probe] pid      = %d\n", (int)getpid());
    printf("[probe] &local_a = %p\n", (void *)&local_a);
    printf("[probe] &local_b = %p\n", (void *)&local_b);
    printf("[probe] &local_c = %p\n", (void *)&local_c);
    printf("[probe] 该你看内存了: $rbp / $rsp / $rip / x/4gx $rbp\n");
    fflush(stdout);

    return local_a + local_b + local_c;
}

static void usage(const char *prog)
{
    printf("用法:\n");
    printf("  %s                查看题目说明\n", prog);
    printf("  %s <ret> <gap>    提交两个观察值, 十六进制请带 0x\n", prog);
    printf("\n");
    printf("  <ret> = frame_probe 栈帧里保存的返回地址 ($rbp+8 处的 8 字节)\n");
    printf("  <gap> = main 的 $rbp 减去 frame_probe 的 $rbp\n");
}

int main(int argc, char **argv)
{
    long sum = frame_probe(0x10, 0x20, 0x30);
    printf("[main ] frame_probe 返回 = %ld (0x%lx)\n",
           sum, (unsigned long)sum);

    if (argc != 3) {
        printf("\n");
        usage(argv[0]);
        printf("\n这一关不考技巧, 只考你敢不敢一格一格地看内存。\n");
        return 0;
    }

    uintptr_t ret = (uintptr_t)strtoull(argv[1], NULL, 0);
    uintptr_t gap = (uintptr_t)strtoull(argv[2], NULL, 0);

    int ok_ret = (ret == g_saved_ret);
    int ok_gap = (gap == g_frame_gap);

    if (ok_ret && ok_gap) {
        printf("\n[PASS] 两个观察值都对上了。\n");
        printf("flag{st4ck_fr4me_%lx_%lx}\n",
               (unsigned long)g_saved_ret, (unsigned long)g_frame_gap);
        return 0;
    }

    printf("\n[FAIL] 还不对。\n");
    printf("  <ret> : %s\n", ok_ret ? "正确" : "不对");
    printf("  <gap> : %s\n", ok_gap ? "正确" : "不对");
    printf("提示: 一个在 $rbp+8 处, 一个是两个 $rbp 的差。\n");
    return 1;
}
