/* ch07 | Linux x86-64 | gcc, see README.md */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <elf.h>

static int read_stack_maps(int *xbit, int *mask, char *out, size_t outlen)
{
    FILE *f = fopen("/proc/self/maps", "r");
    char line[512];

    if (!f)
        return 0;
    while (fgets(line, sizeof line, f)) {
        if (strstr(line, "[stack]")) {
            char *p = strchr(line, ' ');
            if (!p)
                break;
            while (*p == ' ')
                p++;
            *mask = 0;
            if (p[0] == 'r') *mask |= 4;
            if (p[1] == 'w') *mask |= 2;
            if (p[2] == 'x') *mask |= 1;
            *xbit = (p[2] == 'x') ? 1 : 0;
            snprintf(out, outlen, "%s", line);
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

static int read_gnu_stack(unsigned *flags)
{
    FILE *f = fopen("/proc/self/exe", "rb");
    Elf64_Ehdr eh;
    int i;

    if (!f)
        return 0;
    if (fread(&eh, sizeof eh, 1, f) != 1) {
        fclose(f);
        return 0;
    }
    for (i = 0; i < eh.e_phnum; i++) {
        Elf64_Phdr ph;
        if (fseek(f, (long)eh.e_phoff + (long)i * eh.e_phentsize, SEEK_SET) != 0)
            break;
        if (fread(&ph, sizeof ph, 1, f) != 1)
            break;
        if (ph.p_type == PT_GNU_STACK) {
            *flags = ph.p_flags;
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

static int parse3(long *v)
{
    char line[256];
    char *p, *end;
    int i;

    if (!fgets(line, sizeof line, stdin))
        return 0;
    p = line;
    for (i = 0; i < 3; i++) {
        v[i] = strtol(p, &end, 0);
        if (end == p)
            return 0;
        p = end;
    }
    return 1;
}

int main(void)
{
    int xbit = -1, mask = -1;
    unsigned gflags = 0;
    char mapsline[512] = "";
    long v[3];
    int ok = 1;

    setvbuf(stdout, NULL, _IONBF, 0);

    if (!read_stack_maps(&xbit, &mask, mapsline, sizeof mapsline)) {
        printf("读不到 /proc/self/maps 里的 [stack]\n");
        return 1;
    }
    if (!read_gnu_stack(&gflags)) {
        printf("读不到 PT_GNU_STACK\n");
        return 1;
    }

    printf("=== NX 对照 ===\n");
    printf("本进程 [stack] 映射：%s", mapsline);
    printf("请提交三个数：\n");
    printf("  1) 栈是否可执行（1=可执行 0=不可执行）\n");
    printf("  2) 权限掩码（r=4 w=2 x=1，相加）\n");
    printf("  3) PT_GNU_STACK 的 p_flags（十六进制，如 0x6）\n> ");

    if (!parse3(v)) {
        printf("输入无效\n");
        return 1;
    }

    if (v[0] != xbit) {
        ok = 0;
        printf("第 1 项不对\n");
    }
    if (v[1] != mask) {
        ok = 0;
        printf("第 2 项不对\n");
    }
    if ((unsigned long)v[2] != (unsigned long)gflags) {
        ok = 0;
        printf("第 3 项不对\n");
    }

    if (ok) {
        printf("flag{nx_%d_%d_0x%x}\n", xbit, mask, gflags);
        return 0;
    }
    printf("提示：cat /proc/<pid>/maps 看 [stack] 行；readelf -l 看 GNU_STACK\n");
    return 1;
}
