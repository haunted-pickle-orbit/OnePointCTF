#include <windows.h>
#include <stdio.h>
#include <string.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This lab builds a 32-bit PE using MSVC.
#endif

enum { INPUT_CAPACITY = 64, ROUND_COUNT = 6 };

volatile unsigned int g_lab_marker = 0x1234ABCDu;
const char g_lab_banner[] = "UPX-LAB-PAYLOAD-PE32";
const char g_lab_password[] = "rva-2026";

__declspec(noinline) void PrintEnvironment(void)
{
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    printf("%s | pid=%lu | page=%lu | image=%p\n", g_lab_banner,
           GetCurrentProcessId(), info.dwPageSize, (void *)GetModuleHandleW(NULL));
}

__declspec(noinline) int ReadLine(char *input, int capacity)
{
    if (fgets(input, capacity, stdin) == NULL) {
        return 0;
    }

    input[strcspn(input, "\r\n")] = '\0';
    return 1;
}

__declspec(noinline) unsigned int RunRounds(void)
{
    volatile unsigned int total = 0;
    unsigned int round;
    for (round = 1; round <= ROUND_COUNT; ++round) {
        total += round;
    }
    return total;
}

__declspec(noinline) int CheckPassword(const char *input)
{
    return strcmp(input, g_lab_password) == 0;
}

__declspec(noinline) void ShowSuccess(void)
{
    puts("LAB SUCCESS: password accepted.");
}

__declspec(noinline) void ShowFailure(void)
{
    puts("LAB FAILURE: password rejected.");
}

int main(void)
{
    char input[INPUT_CAPACITY];
    unsigned int total;

    PrintEnvironment();
    fputs("Enter lab password: ", stdout);
    fflush(stdout);
    if (!ReadLine(input, INPUT_CAPACITY)) {
        fputs("\nLAB INPUT ERROR: no line was read.\n", stderr);
        return 2;
    }

    total = RunRounds();
    printf("marker=0x%08X rounds_total=%u\n", g_lab_marker, total);
    if (CheckPassword(input)) {
        ShowSuccess();
        return 0;
    }

    ShowFailure();
    return 1;
}
