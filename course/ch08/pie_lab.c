/* ch08 | Linux x86-64 | gcc, see README.md */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <elf.h>
#include <unistd.h>

static int read_etype(unsigned *type)
{
    FILE *f = fopen("/proc/self/exe", "rb");
    Elf64_Ehdr eh;

    if (!f)
        return 0;
    if (fread(&eh, sizeof eh, 1, f) != 1) {
        fclose(f);
        return 0;
    }
    fclose(f);
    *type = (unsigned)eh.e_type;
    return 1;
}

int main(void)
{
    unsigned type = 0;
    unsigned long low12;
    long ans_type, ans_low;
    char line[256];

    setvbuf(stdout, NULL, _IONBF, 0);

    if (!read_etype(&type)) {
        printf("读不到自己的 ELF 头\n");
        return 1;
    }
    low12 = (unsigned long)(uintptr_t)&main & 0xfffUL;

    printf("=== PIE 观察 ===\n");
    printf("先判断两件事：\n");
    printf("  1) 这个二进制是 ET_EXEC 还是 ET_DYN？（用 readelf -h 看 Type）\n");
    printf("  2) &main 的低 12 位是多少？（用 gdb 的 p/x &main，或 nm 的偏移 + /proc/pid/maps 的基址）\n");
    printf("请提交两个数（e_type，低 12 位，十六进制或十进制）：\n> ");

    if (!fgets(line, sizeof line, stdin)) {
        printf("输入无效\n");
        return 1;
    }
    if (sscanf(line, "%li %li", &ans_type, &ans_low) != 2) {
        printf("输入无效\n");
        return 1;
    }

    if ((unsigned long)ans_type == type && (unsigned long)ans_low == low12) {
        printf("flag{p13_%u_%lx}\n", type, low12);
        return 0;
    }
    printf("不对。提示：readelf -h 看 Type；gdb 里 b main 然后 p/x &main\n");
    return 1;
}
