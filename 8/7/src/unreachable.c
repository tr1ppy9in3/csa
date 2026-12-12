#include <stdio.h>

__attribute__((noinline)) int code_checked(int x) {
    switch (x) {
    case 0: return 10;
    case 1: return 20;
    case 2: return 30;
    case 3: return 40;
    default: return -1;
    }
}

__attribute__((noinline)) int code_unreach(int x) {
    switch (x) {
    case 0: return 10;
    case 1: return 20;
    case 2: return 30;
    case 3: return 40;
    default: __builtin_unreachable();
    }
}

int main(void) {
    volatile int v = 7;
    printf("code_checked(2) = %d, code_unreach(2) = %d\n", code_checked(2), code_unreach(2));
    printf("code_checked(7) = %d\n", code_checked(v));
    printf("code_unreach(7) = %d\n", code_unreach(v));
    return 0;
}
